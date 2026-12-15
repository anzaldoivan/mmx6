#!/usr/bin/env bash
# vbench.sh — measured verification-cost baseline (host; 3.3b T27): drives tools/docker/mx.sh on $MX6_VOLUME
# (required) and appends one TSV row per timed run.
#   vbench.sh --self-test [--out <tsv>]     print the full run plan (no docker); check the TSV header (and <tsv>'s
#                                           first line, if the file exists); rc 0
#   vbench.sh run --out <tsv> [--rounds N]  N rounds (default 3) of the plan; header written if <tsv> is new; the
#                                           keys' `thshard.py check` SHARD lines go to <tsv dir>/keys-est.tsv
#   vbench.sh --exec <kind> <cache> [arg]   container side (`mx.sh run`): one timed step, VBENCH-* lines
# Per round: `mx.sh sync --clean`; build cold (wiped tree: make extract, make -j split build) and warm (the same
# split build again, a no-op); per program of PROGS cold (its asm/us/<p>, split stamp, objects, elf and binary
# wiped: its split stamp, then its binary) and warm (objects, elf and binary wiped: its binary). Program steps run
# before the round's fleet (a re-split rewrites include/macro.inc, C0452). Then `mx.sh sync --clean`; fleet cold
# and warm (`make fleet` twice); th-equiv cold and warm; per key of KEYS `make th-propagate-since KEYS=<key>` cold
# and warm, with no sync after the fleet (C0495).
# Each timed run: `bash tools/run.sh t27-<item>-<cache>-r<n> -- mx.sh run bash tools/mmx6/vbench.sh --exec ...`.
# GNU time gives wall_s, cpu_s (user + sys) and rss (max RSS of the children, KB); compiles = *.o under build/us
# newer than the run start, links = *.elf newer (`-` for equiv and keys: their worker trees are gone); build and
# program steps then check every config/check.*.sha hash (untimed). Verdict `rc 0 <gate line>`, else
# `RED rc <r> <gate line|no gate line>`; a red item is skipped in later rounds. A `VBENCH-IDLE` line (load, running
# containers) before each run. Not a fleet rung, not a select trigger (no Makefile/mk reference).
set -uo pipefail
cd "$(git rev-parse --show-toplevel)"

# Chosen once (3.3b T27.c1): main and the largest/smallest overlay by subsegment rows of config/us/rock_NN.yaml
# (rock_11 7; rock_01 1, the first by name of the 1-row ties); five registry keys at the smallest, ~25th, median,
# ~75th percentile of thshard single-key estimates, and one with a refused row.
PROGS=${VBENCH_PROGS:-"main rock_11 rock_01"}
KEYS=${VBENCH_KEYS:-"000acfe3041b923cb74d14e69c7b02ed2795dff7 6508e2b383bda9b31dcf1d2e98e29fc48573f76f
c3eeee905520cc63dd13f57bb6654d3c49ad5457 77715518aea01c666312bc2f5855146dbf0acc00
84b7987c43b11cf1ef3490a62510b82312d2fff9"}
FIELDS=(experiment_id commit sample_id arm host cache_state wall_s cpu_s rss compiles links key_count banks tokens
  verdict log)
HEADER=$(IFS=$'\t'; echo "${FIELDS[*]}")

die() { echo "vbench: $*" >&2; exit 2; }

plan() {  # <rounds>: `r<n> <step> <experiment_id> <cache>` per line
  local r p k c
  for ((r = 1; r <= $1; r++)); do
    echo "r$r sync - -"
    for c in cold warm; do echo "r$r build t27-build-clean $c"; done
    for p in $PROGS; do for c in cold warm; do echo "r$r prog:$p t27-prog-$p $c"; done; done
    echo "r$r sync - -"
    for c in cold warm; do echo "r$r fleet t27-fleet $c"; done
    for c in cold warm; do echo "r$r equiv t27-equiv $c"; done
    for k in $KEYS; do for c in cold warm; do echo "r$r key:$k t27-key-$k $c"; done; done
  done
}

row() { local IFS=$'\t'; echo "$*"; }

exec_step() {  # container: <kind> <cache> [arg]
  local kind=$1 cache=$2 arg=${3:-} mk=.run/vbench j exe o cmd rc ok n
  j=$(nproc); exe=$(python3 tools/mmx6/paths.py MAIN_EXE)
  mkdir -p "$mk"
  case "$kind" in
    build)
      cmd="make -j$j split build"
      if [ "$cache" = cold ]; then rm -rf build/us asm/us expected/us extracted/us; cmd="make extract && $cmd"; fi ;;
    prog)
      case "$arg" in main) o=build/us/$exe ;; rock_*) o=build/us/rock/${arg#rock_}.bin ;; *) die "prog $arg" ;; esac
      rm -rf "build/us/asm/us/$arg" "build/us/src/$arg" "build/us/$arg.elf" "$o"
      cmd="make -j$j $o"
      if [ "$cache" = cold ]; then
        rm -rf "asm/us/$arg" "build/us/split/$arg.stamp"; cmd="make -j$j build/us/split/$arg.stamp && $cmd"
      fi ;;
    fleet) cmd="make fleet" ;;
    equiv) cmd="make th-equiv" ;;
    key) cmd="make th-propagate-since KEYS=$arg" ;;
    *) die "unknown kind $kind" ;;
  esac
  echo "VBENCH-CMD $cmd"
  touch "$mk/start"
  /usr/bin/time -f 'VBENCH-TIME %e %U %S %M' -o "$mk/time" bash -c "$cmd"; rc=$?
  grep '^VBENCH-TIME' "$mk/time" || echo "VBENCH-TIME - - - -"
  case "$kind" in
    build|prog|fleet)
      echo "VBENCH-COUNT $(find build/us -name '*.o' -newer "$mk/start" 2>/dev/null | grep -c .)" \
        "$(find build/us -name '*.elf' -newer "$mk/start" 2>/dev/null | grep -c .)" ;;
    *) echo "VBENCH-COUNT - -" ;;
  esac
  if [ "$kind" = build ] || [ "$kind" = prog ]; then
    n=$(cat config/check.*.sha | grep -c .)
    ok=$(sed 's|  build/|  build/us/|' config/check.*.sha | sha1sum -c - 2>/dev/null | grep -c ': OK$')
    echo "VBENCH-SHA1 sha1 OK $ok of $n"
  fi
  echo "VBENCH-RC $rc"
  return "$rc"
}

gate() {  # <kind> <log>: the gate line, and rc 0 iff it is green
  local g
  case "$1" in
    build|prog) g=$(grep '^VBENCH-SHA1 ' "$2" | tail -n 1); g=${g#VBENCH-SHA1 }
      echo "$g"; [[ "$g" =~ ^sha1\ OK\ ([0-9]+)\ of\ ([0-9]+)$ && ${BASH_REMATCH[1]} == "${BASH_REMATCH[2]}" ]] ;;
    fleet) g=$(grep '^FLEET [0-9]' "$2" | tail -n 1)
      echo "$g"; [[ "$g" =~ ^FLEET\ ([0-9]+)\ of\ ([0-9]+)$ && ${BASH_REMATCH[1]} == "${BASH_REMATCH[2]}" ]] ;;
    equiv) g=$(grep '^EQUIV ' "$2" | tail -n 1); echo "$g"; [[ "$g" == "EQUIV identical "* ]] ;;
    key) g=$(grep '^PROPAGATE DRY-RUN GROUPED ' "$2" | tail -n 1)
      echo "$g"; [[ "$g" == "PROPAGATE DRY-RUN GROUPED 1 of 1 keys; drift 0" ]] ;;
  esac
}

run_one() {  # <round> <step> <experiment_id> <cache>
  local r=$1 step=$2 id=$3 cache=$4 kind arg name out log rc g wall u s rss c l kc verdict
  kind=${step%%:*}; arg=${step#*:}; [ "$arg" = "$step" ] && arg=
  [[ " $STOPPED " == *" $id "* ]] && { echo "VBENCH-SKIP $id $cache $r (red earlier)"; return 0; }
  name="$id-$cache-$r"; [ "$kind" = key ] && name="t27-key-${arg:0:12}-$cache-$r"
  echo "VBENCH-IDLE $(date -u +%Y-%m-%dT%H:%M:%SZ) $name load $(uptime | sed 's/.*load average[s]*: //')" \
    "docker-ps $(docker ps -q | grep -c .)"
  out=$(bash tools/run.sh "$name" --tail 8 -- bash tools/docker/mx.sh run bash tools/mmx6/vbench.sh --exec "$kind" \
    "$cache" $arg); rc=$?
  echo "$out"
  log=$(sed -n 's/^exit=.* log=\([^ ]*\) .*/\1/p' <<<"$out" | tail -n 1)
  [ -f "$log" ] || die "no run.sh log for $name"
  read -r _ wall u s rss < <(grep '^VBENCH-TIME' "$log" | tail -n 1)
  read -r _ c l < <(grep '^VBENCH-COUNT' "$log" | tail -n 1)
  g=$(gate "$kind" "$log") && [ "$rc" -eq 0 ] && verdict="rc 0 $g" || verdict="RED rc $rc ${g:-no gate line}"
  [[ "$verdict" == RED* ]] && STOPPED="$STOPPED $id"
  case "$kind" in key) kc=1 ;; equiv) kc=$(sed -n 's/^EQUIV identical \([0-9]*\) keys.*/\1/p' "$log" | tail -n 1) ;;
    *) kc=- ;; esac
  row "$id" "$COMMIT" "$r" measured "$HOST" "$cache" "${wall:--}" \
    "$(awk -v u="${u:--}" -v s="${s:--}" 'BEGIN { if (u == "-") print "-"; else printf "%.2f", u + s }')" \
    "${rss:--}" "${c:--}" "${l:--}" "${kc:--}" 0 - "$verdict" "$(basename "$log")" >> "$OUT"
  echo "VBENCH-ROW $id $cache $r wall ${wall:--} $verdict"
}

OUT= ROUNDS=3 mode=
case "${1:-}" in
  --exec) shift; exec_step "$@"; exit $? ;;
  --self-test) mode=self; shift ;;
  run) mode=run; shift ;;
  *) die "usage: vbench.sh --self-test [--out <tsv>] | run --out <tsv> [--rounds N] | --exec <kind> <cache> [arg]" ;;
esac
while [ $# -gt 0 ]; do
  case "$1" in --out) OUT=$2; shift 2 ;; --rounds) ROUNDS=$2; shift 2 ;; *) die "unknown argument $1" ;; esac
done

if [ "$mode" = self ]; then
  plan "$ROUNDS"
  echo "VBENCH-PLAN $(plan "$ROUNDS" | grep -vc ' sync ') runs, $(plan "$ROUNDS" | grep -c ' sync ') syncs, $ROUNDS rounds"
  want="experiment_id commit sample_id arm host cache_state wall_s cpu_s rss compiles links key_count banks tokens verdict log"
  [ "$HEADER" = "${want// /$'\t'}" ] || { echo "VBENCH-SELFTEST FAIL header"; exit 1; }
  planted=$(row t27-x c r1 measured h cold 1.0 2.00 3 4 5 - 0 - "rc 0 FLEET 57 of 57" x.log)
  [ "$(awk -F'\t' '{ print NF }' <<<"$planted")" = "${#FIELDS[@]}" ] || { echo "VBENCH-SELFTEST FAIL row"; exit 1; }
  if [ -n "$OUT" ] && [ -f "$OUT" ]; then
    [ "$(head -n 1 "$OUT")" = "$HEADER" ] || { echo "VBENCH-SELFTEST FAIL $OUT header"; exit 1; }
  fi
  echo "VBENCH-SELFTEST OK header ${#FIELDS[@]} fields"
  exit 0
fi

[ -n "$OUT" ] || die "run needs --out <tsv>"
[ -n "${MX6_VOLUME:-}" ] || die "set MX6_VOLUME (a volume of its own; never the shared one)"
mkdir -p "$(dirname "$OUT")"
[ -f "$OUT" ] || echo "$HEADER" > "$OUT"
[ "$(head -n 1 "$OUT")" = "$HEADER" ] || die "$OUT: header differs"
COMMIT=$(git rev-parse --short=12 HEAD)
HOST="docker-amd64-$(docker info --format '{{.NCPU}}')cpu${MX6_CPUS:+-cap$MX6_CPUS}"
STOPPED=
echo "VBENCH-START $(date -u +%Y-%m-%dT%H:%M:%SZ) volume $MX6_VOLUME commit $COMMIT host $HOST rounds $ROUNDS"
est_done=
while read -r r step id cache; do
  if [ "$step" = sync ]; then
    t0=$SECONDS
    bash tools/docker/mx.sh sync --clean </dev/null || die "sync --clean failed ($r)"
    echo "VBENCH-SYNC $r $((SECONDS - t0))s"
    if [ -z "$est_done" ]; then
      est_done=1
      for k in $KEYS; do
        e=$(bash tools/docker/mx.sh run sh -c "echo $k | python3 tools/mmx6/thshard.py check" </dev/null \
          | grep "^SHARD ")
        printf '%s\t%s\n' "$k" "$e" >> "$(dirname "$OUT")/keys-est.tsv"
        echo "VBENCH-EST $k $e"
      done
    fi
    continue
  fi
  run_one "$r" "$step" "$id" "$cache" </dev/null
done < <(plan "$ROUNDS")
echo "VBENCH-END $(date -u +%Y-%m-%dT%H:%M:%SZ) stopped:${STOPPED:- none}"

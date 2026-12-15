#!/usr/bin/env python3
"""aspsx_post.py -- after maspsx, apply what ASPSX does and maspsx does not, for a per-unit-triple C unit (container).

    aspsx_post.py < maspsx.s > out.s      (the Makefile's POST_MASPSX for the units of UNIT_TRIPLE_OBJS)
    aspsx_post.py --self-test             (prints `aspsx_post: control OK`, rc 0)

Rules 1-4 of mmx5-dev tools/build/aspsx_post.py (its cookbook C0510), ported for JP main's unit func_jp_80012190
(3.5b T7.c1; docs/ops/compiler-pin.md ## Per-unit triple (3.5b T7)); all four fire in that unit, applied 2, 4, 3, 1:
1. j fill: `sw $r,SYM` right before `j $Lx` whose slot is nop becomes `lui $at,%hi(SYM); j $Lx; sw $r,%lo(SYM)($at)`.
2. indexed-load temp: `lui $at; addu $at,$at,rs; op rd,%lo(SYM)($at)` takes rd as the temp when rd != rs.
3. epilogue nop: a nop between a load and `j $31` whose delay slot reads the loaded register.
4. epilogue fill: `addu $sp,$sp,N; j $31; nop` becomes `j $31; addu $sp,$sp,N` (maspsx output is noreorder).
"""
import re
import sys

# rule 1, not in a delay slot: the line before the sw is no branch or jump
FILL = re.compile(r"^(?P<pre>(?!(?:b\w*|j\w*)\t)[^\n]*\n)sw\t(?P<reg>\$\w+),(?P<sym>[A-Za-z_]\w*)\n"
                  r"j\t(?P<lab>\$L\w+)\nnop  # DEBUG: branch/jump\n", re.M)
# rule 2, maspsx's EXPAND_AT body for `op rd,SYM(rs)`
INDEXED = re.compile(r"^lui\t\$at,%hi\((?P<sym>[^)\n]+)\)\naddu\t\$at,\$at,(?P<rs>\$\w+)\n"
                     r"(?P<op>lbu|lb|lhu|lh|lw)\t(?P<rd>\$\w+),%lo\((?P=sym)\)\(\$at\)\n", re.M)
# rule 4, the addu not in a delay slot itself
EPI_FILL = re.compile(r"^(?P<pre>(?!(?:b\w*|j\w*)\t)[^\n]*\n)(?P<adj>addu\t\$sp,\$sp,\d+)\n"
                      r"j\t\$31\nnop  # DEBUG: branch/jump\n", re.M)
LOAD = re.compile(r"(?:lbu|lb|lhu|lh|lw)\t(\$\w+),")
STORE = re.compile(r"s[bhw]\t")


def fill_slots(text):
    """Return text with every provable `sw $r,SYM; j $Lx; nop` filled, and the fill count."""
    def repl(m):
        return (f"{m['pre']}.set\tnoat\nlui\t$at,%hi({m['sym']})\nj\t{m['lab']}\n"
                f"sw\t{m['reg']},%lo({m['sym']})($at)\n.set\tat\n")
    return FILL.subn(repl, text)


def use_dest_temp(text):
    """Return text with each indexed load where rd != rs built through rd instead of $at, and the count."""
    def repl(m):
        rd, rs, sym = m["rd"], m["rs"], m["sym"]
        if rd == rs:
            return m[0]
        return f"lui\t{rd},%hi({sym})\naddu\t{rd},{rd},{rs}\n{m['op']}\t{rd},%lo({sym})({rd})\n"
    count = sum(1 for m in INDEXED.finditer(text) if m["rd"] != m["rs"])
    return INDEXED.sub(repl, text), count


def reads_reg(insn, reg):
    """True when insn reads reg: a store reads every operand, any other insn all but its first."""
    ops = insn.split("\t", 1)[1].split(",") if "\t" in insn else []
    if not STORE.match(insn):
        ops = ops[1:]
    return any(re.search(re.escape(reg) + r"(?!\w)", op) for op in ops)


def is_insn(line):
    """True for an instruction line: not blank, comment, directive or label."""
    s = line.strip()
    return bool(s) and not s.startswith(("#", ".")) and not s.endswith(":")


def add_epilogue_nops(text):
    """Return text with a nop before each `j $31` whose slot reads the register its previous insn loads, and the count."""
    lines = text.split("\n")
    out, count = [], 0
    for i, line in enumerate(lines):
        if line.startswith("j\t$31") and i + 1 < len(lines):
            prev = next((l for l in reversed(lines[:i]) if is_insn(l) or l.strip().endswith(":")), "")
            m = LOAD.match(prev.strip())
            if m and reads_reg(lines[i + 1].strip(), m[1]):
                out.append("nop")
                count += 1
        out.append(line)
    return "\n".join(out), count


def fill_epilogue_slots(text):
    """Return text with each `addu $sp,$sp,N; j $31; nop` moved into the `j $31` slot, and the count."""
    return EPI_FILL.subn(lambda m: f"{m['pre']}j\t$31\n{m['adj']}\n", text)


def apply_rules(text):
    """Return text after rules 2, 4, 3 and 1, and the four counts (rule 1..4)."""
    text, n2 = use_dest_temp(text)
    text, n4 = fill_epilogue_slots(text)
    text, n3 = add_epilogue_nops(text)
    text, n1 = fill_slots(text)
    return text, (n1, n2, n3, n4)


def self_test():
    """One fixture per rule, each beside a shape the rule must leave alone."""
    fill = "li\t$2,1\nsw\t$2,D_a\nj\t$L5\nnop  # DEBUG: branch/jump\n"
    fill_kept = ("bne\t$2,$0,$L3\nsw\t$2,D_a\nj\t$L5\nnop  # DEBUG: branch/jump\n"
                 "li\t$2,1\nsh\t$2,D_a\nj\t$L5\nnop  # DEBUG: branch/jump\n")
    temp = "lui\t$at,%hi(D_b)\naddu\t$at,$at,$5\nlbu\t$3,%lo(D_b)($at)\n"
    temp_kept = "lui\t$at,%hi(D_c)\naddu\t$at,$at,$2\nlbu\t$2,%lo(D_c)($at)\n.set\tat\n"
    epi = "#nop # DEBUG: 'j\t$31' does not load from $2\nj\t$31\nsb\t$2,0($3)\n"
    epi_kept = "lw\t$16,16($sp)\nj\t$31\naddu\t$sp,$sp,32\n"
    sp = "lw\t$16,16($sp)\naddu\t$sp,$sp,48\nj\t$31\nnop  # DEBUG: branch/jump\n"
    sp_kept = "beq\t$2,$0,$L7\naddu\t$sp,$sp,48\nj\t$31\nnop  # DEBUG: branch/jump\n"
    out, counts = apply_rules(fill + fill_kept + temp + temp_kept + epi + epi_kept + sp + sp_kept)
    want = ("li\t$2,1\n.set\tnoat\nlui\t$at,%hi(D_a)\nj\t$L5\nsw\t$2,%lo(D_a)($at)\n.set\tat\n" + fill_kept
            + "lui\t$3,%hi(D_b)\naddu\t$3,$3,$5\nlbu\t$3,%lo(D_b)($3)\n" + temp_kept
            + "#nop # DEBUG: 'j\t$31' does not load from $2\nnop\nj\t$31\nsb\t$2,0($3)\n" + epi_kept
            + "lw\t$16,16($sp)\nj\t$31\naddu\t$sp,$sp,48\n" + sp_kept)
    if counts != (1, 1, 1, 1) or out != want:
        print(f"aspsx_post: control FAIL (counts {counts}, want (1, 1, 1, 1))")
        return 1
    print("aspsx_post: control OK")
    return 0


def main():
    args = sys.argv[1:]
    if args == ["--self-test"]:
        return self_test()
    if args:
        sys.exit("usage: aspsx_post.py < in.s > out.s | aspsx_post.py --self-test")
    sys.stdout.write(apply_rules(sys.stdin.read())[0])
    return 0


if __name__ == "__main__":
    sys.exit(main())

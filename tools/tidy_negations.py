#!/usr/bin/env python3
"""Tidy conditions left by tools/degoto.py: `if (c) {} else {` -> `if (!c) {`, `!(a == b)` -> `a != b`."""
import re, sys

INV = {"==": "!=", "!=": "==", "<": ">=", ">=": "<", ">": "<=", "<=": ">"}


def top_level_ops(c):
    d, ops = 0, []
    i = 0
    while i < len(c):
        ch = c[i]
        if ch in "([":
            d += 1
        elif ch in ")]":
            d -= 1
        elif d == 0:
            two = c[i:i + 2]
            if two in ("&&", "||"):
                return None
            if two in ("==", "!=", "<=", ">="):
                ops.append((i, two)); i += 2; continue
            if ch in "<>" and c[i:i + 2] not in ("<<", ">>") and c[i - 1:i + 1] not in ("<<", ">>", "->"):
                ops.append((i, ch))
            if ch == "?":
                return None
        i += 1
    return ops


def negate(c):
    c = c.strip()
    if "=" in re.sub(r"==|!=|<=|>=", "", c):
        return f"!({c})"  # assignment inside: leave the expression alone
    m = re.fullmatch(r"!\s*\((.*)\)", c)
    if m and balanced(m.group(1)):
        return m.group(1).strip()
    ops = top_level_ops(c)
    if ops is not None and len(ops) == 1:
        i, op = ops[0]
        return c[:i].rstrip() + f" {INV[op]} " + c[i + len(op):].lstrip()
    if re.fullmatch(r"[A-Za-z_][\w\.\->\[\]]*", c):
        return f"!{c}"
    m = re.fullmatch(r"!\s*([A-Za-z_][\w\.\->\[\]]*)", c)
    if m:
        return m.group(1)
    return f"!({c})"


def balanced(s):
    d = 0
    for ch in s:
        d += {"(": 1, ")": -1}.get(ch, 0)
        if d < 0:
            return False
    return d == 0


if __name__ == "__main__":
    for path in sys.argv[1:]:
        t = open(path).read()
        lines = t.split("\n")
        out, i = [], 0
        while i < len(lines):
            l = lines[i]
            m = re.match(r"^(\s*)if \((.*)\) \{\s*$", l)
            if m and i + 1 < len(lines) and re.match(r"^\s*\} else \{\s*$", lines[i + 1]) and balanced(m.group(2)):
                out.append(f"{m.group(1)}if ({negate(m.group(2))}) {{")
                i += 2
                continue
            m = re.match(r"^(\s*)if \(!\((.*)\)\) \{\s*$", l)
            if m and balanced(m.group(2)):
                out.append(f"{m.group(1)}if ({negate('!(' + m.group(2) + ')') if False else negate(m.group(2))}) {{")
                i += 1
                continue
            out.append(l)
            i += 1
        open(path, "w").write("\n".join(out))

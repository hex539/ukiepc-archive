#!/usr/bin/env python3

# ⟔☐ᒧ⊐ ᐳ⊓☐ ᒥ🝕ᒬᐸᐳ ⊏ᒥ⟔ᐯᐳ
squares, sses, ls = map(int, input().split())

# █
res = squares * 2

# ▙	▚	▚ ▚ ▜
if ls >= 2:
  res += 3 + sses * 2
  ls -= 2

# ▙	▜
res += 3 * (ls // 2)

print(res)

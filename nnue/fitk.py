import sys
import numpy as np
from convert import RECORD

d = np.memmap(sys.argv[1], dtype=RECORD, mode="r")
s = d["score"].astype(np.float64)
r = d["result"].astype(np.float64) / 2
best = min(range(80, 401, 10),
           key=lambda K: ((1 / (1 + np.exp(-s / K)) - r) ** 2).mean())
for K in range(best - 30, best + 31, 10):
    mse = ((1 / (1 + np.exp(-s / K)) - r) ** 2).mean()
    print(K, round(mse, 5), "<-" if K == best else "")

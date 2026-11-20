import numpy as np

from math_.ntt import ntt
from math_.polynomial_ring import Polynomial


def run():
    """
    Compute NTT of arbitrary polynomial for comparison with output of C
    implementation.
    """
    n = 256
    q = 3329

    p = Polynomial(n=n, q=q, coef=np.arange(0, n, dtype=np.uint16))
    print(ntt(p))


if __name__ == "__main__":
    run()

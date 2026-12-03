import numpy as np

MONTGOMERY_FACTOR = 2**16


def modular_rounding(x: np.ndarray, q: int) -> np.ndarray:
    """
    Round x to 0 if x < q/4 or x > 3q/4, round x to 1 otherwise.
    """
    x = np.mod(x, q)
    return ((x > q // 4) & (x <= 3 * q // 4)).astype(int)


def montgomery_multiplication(a: int, b: int) -> int:
    q = 3329
    q_inv = 62209
    l = 16
    R = 2**l

    c = a * b
    cl = c % R
    ch = (c - cl) >> l

    m = (cl * q_inv) % R
    t = (m * q) >> l
    r = ch - t

    return r

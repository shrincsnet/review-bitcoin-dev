#!/usr/bin/env python3
# Copyright (c) 2026-present The Bitcoin Core developers
# Distributed under the MIT software license, see the accompanying
# file COPYING or http://www.opensource.org/licenses/mit-license.php.
"""Test that two threads signing with one stateful ShrincsKey never share a leaf index.

The counter read is held open at a barrier, so that without a lock around the
read and the increment both threads would see the same value.

Run with: python3 p2mr_shrincs_key_concurrency_test.py
"""
import os
import sys
import threading
import unittest
from unittest import mock

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

from test_framework import p2mr  # noqa: E402


class SlowReadKey(p2mr.ShrincsKey):
    """A key whose counter read lingers, to widen the gap before the increment."""

    def __init__(self, *args, **kwargs):
        self._barrier = threading.Barrier(2, timeout=0.5)
        self._value = 0
        super().__init__(*args, **kwargs)

    @property
    def counter(self):
        value = self._value
        try:
            # Two unguarded signers both get here holding the same value. With a
            # lock the second one cannot, and this times out harmlessly.
            self._barrier.wait()
        except threading.BrokenBarrierError:
            pass
        return value

    @counter.setter
    def counter(self, value):
        self._value = value


class ShrincsKeyConcurrencyTest(unittest.TestCase):
    def test_concurrent_signers_use_different_leaves(self):
        used = []

        def fake_sign(msg, ctx, seckey, counter, rand):
            used.append(counter)
            return b"sig"

        with mock.patch.object(p2mr.shrincs, "shrincs_keygen", lambda seed, structure: (b"sk", b"pk")), \
                mock.patch.object(p2mr.shrincs, "shrincs_sign", fake_sign):
            key = SlowReadKey(b"concurrency")
            threads = [threading.Thread(target=key.sign, args=(msg,)) for msg in (b"one", b"two")]
            for thread in threads:
                thread.start()
            for thread in threads:
                thread.join()

        self.assertEqual(len(used), 2)
        self.assertEqual(sorted(used), [0, 1])
        self.assertEqual(key._value, 2)

    def test_stateless_does_not_touch_counter(self):
        seen = []

        def fake_sign(msg, ctx, seckey, counter, rand):
            seen.append(counter)
            return b"sig"

        with mock.patch.object(p2mr.shrincs, "shrincs_keygen", lambda seed, structure: (b"sk", b"pk")), \
                mock.patch.object(p2mr.shrincs, "shrincs_sign", fake_sign):
            key = p2mr.ShrincsKey(b"stateless")
            key.sign(b"msg", stateless=True)

        self.assertEqual(seen, [None])
        self.assertEqual(key.counter, 0)


if __name__ == "__main__":
    unittest.main()

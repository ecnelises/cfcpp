#pragma once
// The pinned test_macros.h includes this on non-GNU, non-Clang targets.
// These tests never call DoNotOptimize. Do not provide a no-op definition.
extern "C" void _ReadWriteBarrier();

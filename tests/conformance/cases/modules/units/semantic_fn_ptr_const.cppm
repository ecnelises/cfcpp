export module semantic_fn_ptr_const;

export int inc(int x) { return x + 1; }
export int dbl(int x) { return x * 2; }
export int add(int a, int b) { return a + b; }
export int pick(int x) { return x + 1; }
export int pick(long x) { return int(x + 2); }

export constexpr int (*inc_ptr)(int) = &inc;
export inline constexpr int (*inline_inc)(int) = &inc;
export constexpr int (*pick_long)(long) = &pick;

export struct Ops {
  int (*a)(int);
  int (*b)(int, int);
};

export constexpr Ops ops{&inc, &add};
export constexpr int (*fns[2])(int) = {&inc, &dbl};

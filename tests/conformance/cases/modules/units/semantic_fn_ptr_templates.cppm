export module semantic_fn_ptr_templates;

export int twice(int x) { return x * 2; }
export int pick(int x) { return x + 10; }
export int pick(double x) { return int(x); }

export template <int (*F)(int) = nullptr> struct Caller {
  int x;
};

export template <int (*F)(int)> using Alias = Caller<F>;

export using TwiceCaller = Caller<&twice>;
export using PickCaller = Caller<&pick>;
export using NullCaller = Caller<nullptr>;

export TwiceCaller make_twice(int v) { return {v}; }
export PickCaller make_pick(int v) { return {v}; }
export NullCaller make_null(int v) { return {v}; }

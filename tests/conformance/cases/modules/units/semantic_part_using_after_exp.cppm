export module semantic_part_using_after_exp;
export import :core;

export namespace N {
int f(double) { return 42; }
} // namespace N
export using N::f;

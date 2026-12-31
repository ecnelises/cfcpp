export module semantic_part_using_before;
export import :core;

export using N::f;
namespace N {
int f(double) { return 1; }
} // namespace N

export module semantic_part_using_decl_after;
export import :core;

export using N::f;
namespace N {
int f(int x) { return x + 2; }
} // namespace N

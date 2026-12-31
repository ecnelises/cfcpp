export module semantic_part_using_decl;
export import :core;

namespace N {
int f(int x) { return x + 2; }
} // namespace N
export using N::f;

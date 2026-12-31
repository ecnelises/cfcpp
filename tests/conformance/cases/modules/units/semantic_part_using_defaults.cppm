export module semantic_part_using_defaults;
export import :core;

export using N::f;
namespace N {
int f(int n = 40);
}

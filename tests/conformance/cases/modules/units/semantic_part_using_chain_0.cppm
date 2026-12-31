export module semantic_part_using_chain:core;

export namespace N {
int f(int x) { return x + 2; }
} // namespace N
export namespace Q {
using N::f;
}

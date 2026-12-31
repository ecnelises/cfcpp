export module semantic_part_using_dup:core;

export namespace N {
int f(int x) { return x + 2; }
} // namespace N
export using N::f;

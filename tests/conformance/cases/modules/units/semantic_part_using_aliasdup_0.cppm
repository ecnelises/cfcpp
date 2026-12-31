export module semantic_part_using_aliasdup:core;

export namespace N {
struct X {
  int m;
};
} // namespace N
export namespace M {
using N::X;
}

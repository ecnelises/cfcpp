export module semantic_part_using_adl;
export import :core;

export namespace M {
struct X {
  operator int() const { return 40; }
};
using N::f;
} // namespace M

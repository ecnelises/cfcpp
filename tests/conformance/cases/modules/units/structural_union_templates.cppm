export module structural_union_templates;
export union Value {
  int i;
  double d;
};
export template <Value V> struct UTag {
  int bonus = 2;
};
export template <Value V> using UTagAlias = UTag<V>;
export using IntTag = UTag<Value{.i = 40}>;
export using ZeroIntTag = UTag<Value{.i = 0}>;
export using ZeroDblTag = UTag<Value{.d = 0.0}>;
export int read_utags(IntTag a, ZeroIntTag b, ZeroDblTag c) {
  return 40 + a.bonus + b.bonus - c.bonus;
}

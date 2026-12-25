export module structural_nonagg_templates;

export struct EmptyTag {};

export struct BaseVal {
  int base_x;
  constexpr BaseVal(int x) : base_x(x) {}
};

export struct NonAgg : EmptyTag, BaseVal {
  int y;
  constexpr NonAgg(int x, int y) : BaseVal(x), y(y) {}
  int sum() const;
};

int NonAgg::sum() const { return base_x + y; }

export template <NonAgg V> struct Box {
  int extra = 2;
};

export using Box40 = Box<NonAgg{18, 22}>;

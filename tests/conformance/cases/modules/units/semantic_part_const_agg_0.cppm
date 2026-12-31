export module semantic_part_const_agg:core;

export struct Item {
  int n;
};
export int plus(const Item &v = Item{42});

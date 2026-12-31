export module semantic_part_agg_call:core;

export struct Item {
  int n;
};
export int counter = 40;
export Item make() { return {++counter}; }
export int get(Item v = make());

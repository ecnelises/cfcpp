export module semantic_defaulted_eq;

export struct BaseTag {
  int id;
  bool operator==(const BaseTag &) const = default;
};

export struct Inner {
  int a;
  int b;
  bool operator==(const Inner &) const = default;
};

export struct Record : BaseTag {
  Inner pair;
  int items[2];
  bool operator==(const Record &) const = default;
};

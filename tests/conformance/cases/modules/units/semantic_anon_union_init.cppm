export module semantic_anon_union_init;

export struct Pair {
  int x;
  int y;
};

export struct ScalarInit {
  int tag = 1;
  union {
    int a = 42;
    double b;
  };
};

export struct AggInit {
  union {
    Pair p = {20, 22};
    long raw;
  };
};

export struct WithDefaultCtor {
  constexpr WithDefaultCtor() = default;
  union {
    int v = 42;
    char bytes[4];
  };
};

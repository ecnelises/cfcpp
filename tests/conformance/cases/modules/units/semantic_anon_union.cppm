export module semantic_anon_union;

export struct Tagged {
  int tag;
  union {
    int i;
    double d;
  };
};

export int read_tagged(const Tagged &t) { return t.tag == 1 ? t.i : int(t.d); }

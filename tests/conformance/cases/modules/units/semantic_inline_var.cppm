export module semantic_inline_var;

export inline int zero_init;
export inline int counter = 10;

export struct Box {
  int a;
  int b;
  inline static int shared = 5;
};

export inline Box origin{7, 8};

export int read_counter() { return counter; }
export int read_shared() { return Box::shared; }
export int read_origin_sum() { return origin.a + origin.b; }

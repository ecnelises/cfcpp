export module self_defaults;

export struct Seq {
  int a = 10;
  int b = a + 5;
  int c = this->b + 2;
};

export template <int N = 10> struct TSeq {
  int x = N;
  int y = x + 5;
  int z = this->y * 2;
};

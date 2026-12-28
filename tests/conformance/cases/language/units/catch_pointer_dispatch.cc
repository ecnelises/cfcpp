struct Root {
  int x = 20;
};
struct Other {
  int y = 22;
};
struct Holder : virtual Root {
  int pad = 10;
};
struct Final : Other, Holder {
  long long end[5];
};
void raise(Holder *p) { throw p; }
void raise_final(Final *p) { throw p; }
void raise_value(int ***p) { throw p; }

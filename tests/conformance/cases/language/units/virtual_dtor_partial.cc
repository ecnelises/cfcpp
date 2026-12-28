extern int visits;
struct V {
  ~V();
};
struct A : virtual V {
  ~A();
};
A::~A() { visits += 20; }

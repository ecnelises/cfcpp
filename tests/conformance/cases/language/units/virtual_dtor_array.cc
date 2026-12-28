extern int count;
struct V {
  ~V();
};
struct A : virtual V {
  ~A();
};
A::~A() { count += 10; }

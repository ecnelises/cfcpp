extern int trace;
struct V {
  ~V();
};
struct A : virtual V {
  ~A();
};
A::~A() { trace = trace * 10 + 1; }

extern int trace;
struct V {
  ~V();
};
struct A : virtual V {
  virtual ~A();
};
A::~A() { trace = trace * 10 + 2; }

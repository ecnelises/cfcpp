int trace;
struct First {
  virtual int value() const { return 40; }
};
struct Base {
  virtual ~Base();
};
struct Item : First, Base {
  Item();
  ~Item() override;
};
Item::Item() {}
Item::~Item() { trace = trace * 10 + 1; }
Base::~Base() { trace = trace * 10 + 2; }

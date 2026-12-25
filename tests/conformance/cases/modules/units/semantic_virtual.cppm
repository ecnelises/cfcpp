export module semantic_virtual;

export struct Shape {
  virtual ~Shape() = default;
  virtual int area() const = 0;
  virtual int kind() const;
};

int Shape::kind() const { return 1; }

export struct Rect : Shape {
  int w;
  int h;
  constexpr Rect(int a, int b) : w(a), h(b) {}
  int area() const override;
  int kind() const final override;
};

int Rect::area() const { return w * h; }
int Rect::kind() const { return 2; }

export int eval_shape(const Shape &s);
int eval_shape(const Shape &s) { return s.area() + s.kind(); }

export module semantic_class_members;

export struct Box {
  using Value = int;
  using Self = Box;
  static int count;
  inline static const int scale = 3;
  static constexpr int bias = 5;
  static const int fixed = 4;

protected:
  static constexpr int prot_val = 9;

private:
  using Secret = long;
  static constexpr int hidden = 99;

public:
  Value v;
  int read_hidden() const;
};

int Box::count = 21;
int Box::read_hidden() const { return hidden - 99 + v; }

export module semantic_nested_types;

export struct Outer {
  struct Inner {
    int x;
    int get() const;
  };
  enum class Mode : int { Fast = 10, Safe = 20 };
  enum Flag { Base = 5, Extra = 7 };
  struct Deep {
    struct Leaf {
      int z;
    };
  };

protected:
  struct ProtInner {
    int v;
  };

private:
  struct PrivInner {
    int secret;
  };
  enum class PrivMode { Hidden = 1 };

public:
  Inner inner;
  int run(Mode m) const;
};

int Outer::Inner::get() const { return x; }
int Outer::run(Mode m) const { return inner.get() + int(m); }

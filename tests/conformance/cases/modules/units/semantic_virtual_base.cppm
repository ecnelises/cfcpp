export module semantic_virtual_base;

export struct Root {
  int shared;
  virtual ~Root() = default;
  virtual int tag() const;
};
int Root::tag() const { return 1; }

export struct Left : virtual Root {
  int l;
  int tag() const override;
};
int Left::tag() const { return 2; }

export struct Right : virtual Root {
  int r;
};

export struct Diamond : Left, Right {
  int d;
  int sum() const;
};
int Diamond::sum() const { return shared + l + r + d; }

export int read_root(const Root &r);
int read_root(const Root &r) { return r.shared + r.tag(); }

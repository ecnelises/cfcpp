export module semantic_path_this;

export template <class Base> struct Derived : Base {
  int read() { return this->Base::fetch(40); }
};

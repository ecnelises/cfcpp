export module reflect_import_field;
export struct A {
  int x;
};
export struct B : A {
  using A::x;
};

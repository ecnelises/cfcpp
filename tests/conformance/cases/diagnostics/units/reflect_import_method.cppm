export module reflect_import_method;
export struct A {
  int fn();
};
export struct B : A {
  using A::fn;
};

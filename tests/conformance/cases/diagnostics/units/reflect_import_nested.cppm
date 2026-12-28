export module reflect_import_nested;
export struct A {
  struct Item {};
};
export struct B : A {
  using A::Item;
};

export module reflect_import_classenum;
export enum class E { Item };
export struct B {
  using enum E;
};

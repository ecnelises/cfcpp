export module semantic_template_using_enum;

export enum class Mode { A = 20, B = 22 };

export template <class T> struct ModeBox {
  using enum Mode;
  T value = 20;
};

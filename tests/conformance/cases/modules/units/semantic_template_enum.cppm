export module semantic_template_enum;

export template <class T, int N>
struct Tagged {
  enum class Mode : int { Idle = 0, Ready = N, Next };
  enum { Width = sizeof(T), Twice = sizeof(T) * 2 };
  T value;
};

export module semantic_template_dtor_body;

export template <class T> concept Wide = sizeof(T) >= 4;

export template <class T> struct Guard {
  T *out;
  T delta;
  constexpr Guard(T *p, T d) : out(p), delta(d) {}
  constexpr ~Guard() { *out += delta; }
};

export template <class T> struct Tracked {
  T *out;
  constexpr Tracked(T *p) : out(p) {}
  constexpr ~Tracked()
    requires Wide<T>
  {
    *out += int(sizeof(T));
  }
  ~Tracked() = default;
};

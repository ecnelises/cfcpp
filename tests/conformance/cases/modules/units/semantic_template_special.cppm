export module semantic_template_special;

export template <class T>
struct Handle {
  T v;
  constexpr Handle() = default;
  constexpr explicit Handle(T x) noexcept : v(x) {}
  constexpr Handle(const Handle &) = default;
  constexpr Handle(Handle &&) = default;
  constexpr Handle &operator=(const Handle &) noexcept = default;
  Handle &operator=(Handle &&) = delete;
  constexpr ~Handle() noexcept = default;
  constexpr T get() const { return v; }
};

export template <class T>
struct Dead {
  T v;
  ~Dead() = delete;
};

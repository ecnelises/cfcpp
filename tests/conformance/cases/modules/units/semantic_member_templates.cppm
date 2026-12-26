export module semantic_member_templates;

export template <class T>
concept Wide = sizeof(T) >= sizeof(int);

export template <class T>
struct Box {
  T value;

  template <class U>
  constexpr auto add(U x) const {
    return value + x;
  }

  template <class U>
  constexpr U as() const {
    return static_cast<U>(value);
  }

  template <int K>
  constexpr auto scaled() const {
    return value * K;
  }

  template <Wide U>
  constexpr auto add_wide(U x) const {
    return value + x;
  }

  template <class... Us>
  constexpr auto add_all(Us... xs) const {
    return (value + ... + xs);
  }

  template <class... Us>
  constexpr T offset(T k = 42, Us... xs) const {
    return (k + ... + xs);
  }

  template <class U>
  static constexpr U passthrough(U x) {
    return x;
  }
};

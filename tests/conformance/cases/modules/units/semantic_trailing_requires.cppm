export module semantic_trailing_requires;

export template <class T> concept IsLarge = sizeof(T) >= 4;

export template <class T>
constexpr int score(T x)
  requires IsLarge<T>
{
  return static_cast<int>(x) + 10;
}

export template <class T>
constexpr int score(T x)
  requires(!IsLarge<T>)
{
  return static_cast<int>(x) + 2;
}

export template <class T>
constexpr T safe_dbl(T x)
  requires(sizeof(T) >= 2 && sizeof(T) <= 8)
{
  return x * 2;
}

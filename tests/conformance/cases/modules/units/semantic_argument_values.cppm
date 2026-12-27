export module semantic_argument_values;
export inline constexpr int answer = 42;
export enum class Limit { first = 1, last = 2 };

export template<class T, auto A, auto B, auto C, auto D>
concept Values = (sizeof(T) > 0 && A == A && B == B && C == C && D == D);
export template<class T>
concept Numeric = Values<T, 2u, 0xF32, Limit::last, answer> && true;
export template<class T>
concept Real = Values<T, 0x1p-149f, 0x1.0000000000001p0, 0x1p-1074, -0.0> && true;

export template<class T, long double X = 0.5L>
concept Scale = X * sizeof(T) >= 2.0;
export template<class T>
concept Scaled = Scale<T> && true;

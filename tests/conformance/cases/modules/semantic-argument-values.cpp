/* cf-test
purpose = "Retain literal types, floating values and provider names in mappings projected from semantic concept declarations."
clauses = ["module.interface", "temp.constr.atomic", "temp.type", "lex.fcon", "lex.icon"]
mode = "run"
result = 42
units = ["units/semantic_argument_values.cppm"]
*/
import semantic_argument_values;
template<class T> requires Values<T, 2u, 3890, Limit::last, 42>
constexpr int integral(T) { return 1; }
template<class T> requires Numeric<T>
constexpr int integral(T) { return 12; }

template<class T> requires Values<T, 0x1p-149f, 1.0000000000000002, 0x1p-1074, -0.0>
constexpr int real(T) { return 1; }
template<class T> requires Real<T>
constexpr int real(T) { return 13; }

template<class T> requires Scale<T, 0.5L>
constexpr int scaled(T) { return 1; }
template<class T> requires Scaled<T>
constexpr int scaled(T) { return 17; }

static_assert(integral(0) == 12 && real(0) == 13 && scaled(0) == 17);
int main() { return integral(0) + real(0) + scaled(0); }

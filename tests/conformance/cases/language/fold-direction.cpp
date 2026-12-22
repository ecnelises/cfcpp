/* cf-test
purpose = "Left and right unary folds associate in opposite directions for non-associative operators."
clauses = ["expr.prim.fold"]
mode = "run"
result = 0
*/
template<class... Ts> constexpr int left(Ts... xs) { return (... - xs); }
template<class... Ts> constexpr int right(Ts... xs) { return (xs - ...); }
int main() {
    return left(11, 3, 4) == 4 && right(11, 3, 4) == 12 ? 0 : 1;
}

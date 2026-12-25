/* cf-test
purpose = "Fold each earlier constant once before expanding a repeated parameter in a later default."
clauses = ["temp.arg.nontype", "temp.param", "temp.alias", "temp.inst"]
mode = "run"
result = 42
*/
template<int N,
         int N1 = N + N - N,
         int N2 = N1 + N1 - N1,
         int N3 = N2 + N2 - N2,
         int N4 = N3 + N3 - N3,
         int N5 = N4 + N4 - N4,
         int N6 = N5 + N5 - N5,
         int N7 = N6 + N6 - N6,
         int N8 = N7 + N7 - N7,
         int N9 = N8 + N8 - N8,
         int N10 = N9 + N9 - N9,
         int N11 = N10 + N10 - N10,
         int N12 = N11 + N11 - N11,
         int N13 = N12 + N12 - N12,
         int N14 = N13 + N13 - N13,
         int N15 = N14 + N14 - N14,
         int N16 = N15 + N15 - N15,
         int N17 = N16 + N16 - N16,
         int N18 = N17 + N17 - N17,
         int N19 = N18 + N18 - N18,
         int N20 = N19 + N19 - N19,
         int N21 = N20 + N20 - N20,
         int N22 = N21 + N21 - N21,
         int N23 = N22 + N22 - N22,
         int N24 = N23 + N23 - N23,
         int N25 = N24 + N24 - N24>
struct Many { static constexpr int value = N25; };
template<int K> using Forward = Many<K>;
int main() { return Forward<42>::value; }

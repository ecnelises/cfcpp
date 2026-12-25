/* cf-test
purpose = "An explicit override skips the invalid inner default and is available to a later argument."
clauses = ["temp.arg.nontype", "temp.param", "temp.alias"]
mode = "run"
result = 42
*/
template<int N, int M = 42 / N, int K = M + 2> struct Block { char bytes[K]; };
template<int N> using Packet = Block<N, 40>;
int main() { return sizeof(Packet<0>); }

/* cf-test
purpose = "Reach an external array through a pair of using-declarations."
clauses = ["dcl.link"]
mode = "run"
result = 42
*/
namespace a {
extern "C" int value[2];
}
namespace b {
extern "C" {
int value[2] = {19, 23};
}
} // namespace b
using a::value;
using b::value;
int main() { return value[0] + value[1]; }

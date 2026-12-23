/* cf-test
purpose = "Preserve precision and recover distribution parameters from a stream."
clauses = ["rand.req.dist", "rand.dist.uni.real", "rand.dist.bern.bernoulli"]
mode = "run"
result = 42
hosted = true
*/
#include <random>
#include <sstream>
int main() {
  std::uniform_real_distribution<> d(-0.1234567891234567, 5.25), copy;
  std::bernoulli_distribution coin(0.125), other;
  std::stringstream stream;
  stream.precision(3);
  stream << d << ' ' << coin;
  if (stream.precision() != 3)
    return 1;
  stream >> copy >> other;
  if (stream.fail() || d.param() != copy.param() || coin.param() != other.param())
    return 2;
  return 42;
}

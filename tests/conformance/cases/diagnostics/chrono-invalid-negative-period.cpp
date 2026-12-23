/* cf-test
purpose = "Reject an invalid duration template argument."
clauses = ["time.duration"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <chrono>
using namespace std::chrono;
struct Epoch {};
duration<int, std::ratio<-1>> x; // cf-fail

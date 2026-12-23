/* cf-test
purpose = "Reject a negative minimum bound on the maximum count."
clauses = ["thread.sema.cnt"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <semaphore>
std::counting_semaphore<-1> s(0); // cf-fail

/* cf-test
purpose = "errno designates a modifiable int lvalue that accepts the standard error values."
clauses = ["cerrno.syn"]
mode = "run"
result = 0
hosted = true
*/
#include <cerrno>
int main() {
    int* p = &errno;
    errno = EDOM;
    if (*p != EDOM) return 1;
    *p = ERANGE;
    return errno == ERANGE && EILSEQ != 0 ? 0 : 2;
}

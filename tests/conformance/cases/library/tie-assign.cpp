/* cf-test
purpose = "Assigning into tie copies values into the original variables and ignore discards its corresponding source element."
clauses = ["tuple.creation","tuple.assign"]
mode = "run"
result = 42
*/
#include <tuple>
#include <utility>
int main() {
    int a=1,b=2;
    std::tie(a,std::ignore,b)=std::tuple{14,999,28};
    long result=0;
    std::tie(result,std::ignore)=std::make_pair(a+b,0);
    int first=0,second=0;
    std::tie(first,second)=std::tie(a,b);
    a=200;
    return first+second==result ? result : 1;
}

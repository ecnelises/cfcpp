#pragma once
#include "front/token.hpp"
#include "ir/ir.hpp"
#include "tools/options.hpp"
#include <deque>
#include <optional>
#include <unordered_map>
#include <unordered_set>

namespace cf::front {
struct Type;
struct Record;
struct Function;
struct Variable;
struct Node;
struct Template;
using Ty = Type*;
using Expr = Node*;
using Args = vector<Expr>;
using Types = vector<Ty>;
using Vars = vector<Variable*>;
using Overloads = vector<Function*>;
template <class T> using Map = std::unordered_map<string, T>;

enum class K {
    Void,
    Bool,
    Char,
    SChar,
    UChar,
    Char8,
    Char16,
    Char32,
    WChar,
    Short,
    UShort,
    Int,
    UInt,
    Long,
    ULong,
    LLong,
    ULLong,
    Float,
    Double,
    LongDouble,
    Null,
    Auto,
    Deduced,
    Ptr,
    Ref,
    RRef,
    Array,
    Fn,
    Record,
    Enum
};
struct Type {
    K k;
    string name;
    int bytes = 0, alignment = 1;
    bool isConst = false, isVolatile = false;
    Ty plain = nullptr, elem = nullptr;
    int count = 0;
    Types params;
    bool variadic = false, scoped = false;
    Record* record = nullptr;
    Template* deduction = nullptr;
    bool needsInfo = false;

    bool integral() const { return k >= K::Bool && k <= K::ULLong; }
    bool real() const { return k >= K::Float && k <= K::LongDouble; }
    bool number() const { return integral() || real() || (k == K::Enum && !scoped); }
    bool ptr() const { return k == K::Ptr; }
    bool array() const { return k == K::Array; }
    bool ref() const { return k == K::Ref || k == K::RRef; }
    bool object() const { return k == K::Record; }
    bool aggregate() const { return object() || array(); }
    bool scalar() const { return number() || ptr() || k == K::Null || k == K::Enum; }
    bool placeholder() const { return k == K::Auto || ((ref() || ptr()) && elem->k == K::Auto); }
    bool incomplete() const;
    int size() const;
    int align() const;
    int rank() const;
    ir::Type irType() const;
};
struct TypeSystem {
    Target target;
    std::deque<Type> pool;
    Map<Ty> builtins;
    Ty decltypeAuto = nullptr;
    Ty basic[int(K::Enum) + 1] = {};
    explicit TypeSystem(Target target);
    Ty add(Type type);
    Ty operator[](K k) const { return basic[int(k)]; }
    Ty qualify(Ty type, bool c, bool v = false);
    Ty ptr(Ty type);
    Ty ref(Ty type, bool rvalue = false);
    Ty array(Ty elem, int count, Loc loc);
    Ty function(Ty result, const Types& params, bool variadic = false);
    Ty decay(Ty t);
    Ty promote(Ty type);
    Ty common(Ty lhs, Ty rhs);
    Ty unsignedOf(Ty t);
    Ty sizeType() const { return (*this)[target.longSize() == 8 ? K::ULong : K::ULLong]; }
    Ty diffType() const { return (*this)[target.longSize() == 8 ? K::Long : K::LLong]; }
    Ty integer(const Integer& n, const Loc& loc);

  private:
    Ty intern(Type t);
    Map<Ty> structural;
};

enum class N {
    Literal,
    Name,
    String,
    Function,
    This,
    Unary,
    Binary,
    Assign,
    Update,
    Conditional,
    Cast,
    Address,
    Deref,
    Field,
    Call,
    Indirect,
    Init,
    Construct,
    New,
    Delete,
    IsConstant,
    Unresolved,
    Empty,
    Block,
    Decl,
    Return,
    If,
    For,
    While,
    Do,
    Switch,
    Case,
    Break,
    Continue,
    Goto,
    Label,
    SetDynamic,
    TypeId,
    Try,
    Handler,
    Throw,
    ExceptionOp,
    Atomic,
    BitCast,
    Trap
};
string_view nodeName(N n);
struct Node {
    N kind;
    Loc loc;
    Ty type = nullptr;
    Args children;
    string text;
    uint64_t bits = 0;
    Variable* var = nullptr;
    Function* fn = nullptr;
    bool lvalue = false;
    bool xvalue = false;
    bool checked = false, parenthesized = false;
    Expr arg(size_t index = 0) const { return children.at(index); }
    Json json() const;
};
enum class Storage { Local, Parameter, Global, Field, Enumerator };
struct Variable {
    string name;
    Ty type;
    Loc loc;
    Storage storage = Storage::Local;
    string symbol;
    int offset = 0;
    Expr init = nullptr;
    Expr folded = nullptr;
    Expr binding = nullptr;
    std::optional<ir::Data> image;
    bool constant = false, isStatic = false, external = false, mutableField = false;
    bool blockStatic = false, inlineStorage = false;
    bool isBase = false, hiddenBase = false;
    string finalizer;
    Json json() const;
};
struct Function {
    string name, symbol;
    Loc loc;
    Ty result = nullptr, returnPattern = nullptr;
    Vars params;
    Expr body = nullptr;
    Record* owner = nullptr;
    Variable* self = nullptr;
    bool variadic = false, constant = false, immediate = false, local = false, weak = false;
    bool isConst = false, isStatic = false, cLink = false, isDeleted = false, ctor = false,
         dtor = false;
    bool instantiated = false, defined = false;
    bool noThrow = false, constrained = false;
    int templateOrder = 0;
    K refQualifier = K::Void;
    bool isVirtual = false, isOverride = false, isFinal = false, pure = false;
    bool canPropagate = false;
    int vslot = -1;
    Function* conversion = nullptr;
    bool method() const { return owner && !isStatic; }
    Ty type(TypeSystem& types) const;
    Json json() const;
};
struct DispatchSlot {
    Function* target;
    int adjustment;
};
struct DispatchTable {
    int offset = 0;
    vector<DispatchSlot> slots;
    string symbol;
};
struct Record {
    string name;
    Loc loc;
    Ty type = nullptr;
    int size = 0, align = 1;
    bool complete = false, isUnion = false, isClass = false;
    bool lambda = false, captureless = false;
    bool isFinal = false, abstract = false, virtualDestructor = false;
    Vars bases;
    vector<DispatchTable> tables;
    bool polymorphic() const { return !tables.empty(); }
    int offsetTo(const Record* base, bool publicOnly = true) const;
    void layoutDispatch();
    Vars fields;
    Overloads methods;
    Variable* field(string_view name) const;
    Json json() const;
};
struct Scope {
    Map<Variable*> vars;
    Map<Ty> names;
    vector<string> usingNS;
    Map<vector<string>> packs;
};
struct DelayedBody {
    Tokens tokens;
    vector<Scope> scopes;
    string ns;
    Record* owner;
    int depth;
};
// Store argument identity independently of the diagnostic spelling of a
// class specialization. A non-type argument has a folded value.
struct TemplateArgument {
    Ty type = nullptr;
    Expr value = nullptr;
};
struct TemplateInstance {
    string name;
    vector<TemplateArgument> args;
};
struct TemplateParam {
    string name;
    bool type = true, pack = false;
    Tokens fallback, declared;
};
struct Template {
    string name, scope;
    Loc loc;
    vector<TemplateParam> params;
    Tokens body, constraint;
    vector<Tokens> pattern;
    bool partial = false;
    bool isConcept = false, guide = false;
    bool record = false, alias = false, variable = false;
    Record* owner = nullptr;
    vector<Scope> environment;
};
struct Context {
    const Options& opt;
    TypeSystem types;
    std::deque<Node> nodes;
    std::deque<Variable> variables;
    std::deque<Function> functions;
    std::deque<Record> records;
    std::deque<Template> templates;
    Map<Ty> names;
    Map<Variable*> globals;
    std::unordered_map<Ty, Vars> enumerators;
    Map<Overloads> overloads;
    Map<vector<Template*>> generic;
    Map<Function*> instantiated;
    std::unordered_map<Function*, DelayedBody> delayed;
    Map<Ty> typeInstances;
    std::unordered_map<Ty, TemplateInstance> instances;
    Map<string> namespaceAlias;
    std::unordered_set<string> namespaces;
    vector<ir::Data> strings;
    Map<string> literals;
    bool exceptions = false;
    int unique = 0;
    explicit Context(const Options& options)
        : opt(options), types(opt.target), names(types.builtins) {}
    Expr make(N k, Loc loc, Ty t = nullptr, Args children = {}, string text = {});
    Expr literal(Loc loc, Ty type, uint64_t n);
    Expr use(Variable* var, Loc loc);
    Variable* variable(string name, Ty type, Loc loc, Storage storage);
    Expr stringNode(const Token& t, const Quoted& spelling);
    string mangle(const Function& f) const;
    Json json() const;
};
string typeCode(Ty type);
string infoSymbol(Ty type);
string unqualified(string_view name);
string scopeOf(string_view name);
struct Constant {
    uint64_t bits = 0;
    string address;
    int64_t offset = 0;
};
void staticInitialize(Context& ctx, Variable& var, bool required);
std::optional<Constant> tryConstant(Context& ctx, Expr expr, bool required = false);
uint64_t constant(Context& ctx, Expr expr);
ir::Module lower(Context& ctx);
} // namespace cf::front

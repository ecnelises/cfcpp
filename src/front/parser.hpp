#pragma once
#include "front/ast.hpp"

namespace cf::front {
struct Spec {
    bool constant = false, immediate = false, inlineDecl = false, isStatic = false,
         external = false;
    bool friendDecl = false, mutableField = false, init = false, explicitCtor = false;
    bool isVirtual = false;
    int align = 0;
};
struct Declarator {
    Ty type = nullptr;
    string name;
    Loc loc;
    Vars params;
    bool function = false, variadic = false;
};
class Parser {
    friend struct TemplateMatch;
    Context& ctx;
    TypeSystem& ty;
    Tokens tokens;
    size_t pos = 0;
    Token eof;
    vector<Scope> scopes;
    string ns;
    Function* fn = nullptr;
    Record* owner = nullptr;
    Variable* self = nullptr;
    bool cLink = false, constrained = false;
    int loops = 0, switches = 0, depth = 0, unevaluated = 0, templateDepth = 0;
    string specialization;
    int templateOrder = 0;
    int localStaticIndex = 0;
    vector<std::pair<Function*, Tokens>> deferred;
    std::unordered_map<Expr, vector<Tokens>> explicitTemplateArgs;
    struct Depth {
        Parser& p;
        explicit Depth(Parser& p) : p(p) {
            if (++p.depth > 512) p.error("parser nesting limit exceeded");
        }
        ~Depth() { --p.depth; }
    };
    const Token& peek(size_t n = 0) const {
        return pos + n < tokens.size() ? tokens[pos + n] : eof;
    }
    bool done() const { return pos >= tokens.size(); }
    bool is(string_view s, size_t n = 0) const { return peek(n).is(s); }
    Token pop();
    bool take(string_view s);
    Token need(string_view s);
    Token identifier();
    [[noreturn]] void error(string message) const;
    [[noreturn]] void diagnostic(const Loc& loc, string message, string code = "E.sema") const;
    void since(int year, Loc loc, string feature) const;
    void attributes();
    Tokens group(string_view open, string_view close, bool edges = false);
    void skipStatement();
    string qualify(string_view name) const;
    string scopeName() const;
    Record* memberOwner(Record* record, const string& name, Loc loc) const;
    vector<string> paths(const string& name) const;
    string qualifiedId(bool allowOperator = false);
    string operatorId();
    Ty lookupType(const string& name) const;
    Variable* lookup(const string& name) const;
    Overloads candidates(const string& name) const;
    Overloads functions(const string& name, const Args& args, Loc loc,
                        const vector<Tokens>* explicitList = nullptr);
    void declare(Variable* v);
    void alias(string name, Ty t, Loc loc);
    void push() { scopes.emplace_back(); }
    void leave() { scopes.pop_back(); }
    Expr literal(Loc loc, uint64_t n, K k = K::Int) { return ctx.literal(loc, ty[k], n); }
    Expr empty(Loc loc) { return ctx.make(N::Empty, loc); }
    bool typeStart() const;
    bool declStart() const;
    Ty specifiers(Spec& spec, bool allowDefinition = false);
    Ty typeId();
    Ty enclosedType();
    Ty pointerOps(Ty type);
    Ty deduce(Ty pattern, Expr init, const Loc& loc);
    Declarator declarator(Ty base, bool parameter = false, bool abstract = false);
    Vars parameters(bool& variadic);
    Ty record(bool define);
    Ty enumeration(bool define);
    void recordBody(Record* r);
    void baseClause(Record* r);
    Expr baseCast(Expr e, Ty target, int offset);
    Expr dynamicCast(Expr e, Ty target, Loc loc);
    Expr typeIdExpression(Loc loc);
    void item();
    void namespaceDecl();
    void usingDecl();
    void staticAssert();
    Expr declaration(bool global, bool field = false);
    Tokens bindingNames();
    Expr decompose(const Tokens& names, Ty pattern, const Spec& spec, Expr init, bool global);
    Function* function(const Declarator& d, const Spec& spec, bool ctor = false, bool dtor = false);
    void functionBody(Function* f);
    void requireBody(Function* f, const Loc& use);
    Expr statement();
    Expr tryBlock();
    Expr throwExpression(Loc loc);
    Expr atomicExpression(Loc loc);
    Expr bitCast(Loc loc);
    Expr compound(bool scope = true);
    Expr forLoop(Loc loc);
    Expr condition();
    Expr initializer(Ty type, bool direct = false);
    Expr initialize(Ty type, Expr value, bool list = false);
    Expr braced();
    Args list(string_view end, bool trailing = false);
    Expr expression(int minimum = 1);
    Expr prefix();
    Expr primary();
    Expr lambda();
    Expr lambdaPointer(Expr e, Ty dest);
    void templateParameters(Template& def);
    void inventParameters(Template& def);
    const vector<string>* pack(const string& name) const;
    void expandPacks();
    string packIndex(const string& name, Loc loc);
    Expr postfix(Expr value);
    Expr named(string name, Loc loc);
    Expr stringValue();
    Expr number(const Token& token);
    Expr member(Expr object, string name, Loc loc, bool arrow);
    Expr call(Expr callee, Args args, Loc loc);
    Expr invoke(Function* function, Args args, Expr object, Loc loc);
    Expr construct(Ty type, Args args, Loc loc);
    Expr unary(string op, Expr value, Loc loc, bool postfix = false);
    Expr binary(string op, Expr a, Expr b, Loc loc);
    Expr conditional(Expr cond, Expr yes, Expr no, Loc loc);
    Expr assign(string op, Expr dest, Expr src, Loc loc);
    Expr address(Expr value, Loc loc);
    Expr deref(Expr value, Loc loc);
    Expr decay(Expr value);
    Expr convert(Expr value, Ty to, bool explicitCast = false);
    Expr boolean(Expr value) { return convert(value, ty[K::Bool]); }
    int rank(Expr arg, Ty to) const;
    void modifiable(Expr value, Loc loc);
    Function* resolve(const Overloads& set, const Args& args, Expr object, Loc loc, string name);
    void templateDecl();
    Tokens requiresClause();
    void addConstraint(Template& def, Tokens predicate);
    bool satisfies(const Template& def);
    Expr requiresExpression();
    bool requirements();
    bool canThrow(Expr e) const;
    string bind(const Template& def, vector<Tokens> args, const Args& callArgs, Loc loc);
    Ty templateType(string name, Loc loc);
    Ty instantiateClass(const Template& def, const string& key, Loc loc);
    Ty deduceClass(Ty placeholder, Expr init, Loc loc);
    bool deductionGuide();
    Expr templateVariable(Template& def, Loc loc);
    bool followsTemplateScope() const;
    Ty transform();
    Expr trait();
    vector<Tokens> templateArgs();
    Overloads specialize(const string& name, const vector<Tokens>& explicitArgs, const Args& args,
                         Loc loc);

  public:
    Parser(Context& c, Tokens tokens);
    void translationUnit();
};
} // namespace cf::front

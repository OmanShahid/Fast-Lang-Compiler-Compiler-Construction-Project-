#ifndef AST_H
#define AST_H

#include <string>
#include <vector>

// Forward declarations for AST node types
class ASTNode;
class Expression;
class Statement;
class Declaration;

// Base AST node
class ASTNode {
public:
    virtual ~ASTNode() {}
    virtual void generateCode(std::vector<std::string>& code) = 0;
};

// Statement base class
class Statement : public ASTNode {
public:
    virtual ~Statement() {}
};

// Expression node types
class Expression : public ASTNode {
public:
    std::string type;
    virtual std::string getExpressionType() { return type; }
};

// Binary expression (e.g., a + b, a < b)
class BinaryExpression : public Expression {
public:
    Expression* left;
    Expression* right;
    std::string op;

    BinaryExpression(Expression* l, std::string o, Expression* r)
        : left(l), right(r), op(o) {
    }

    ~BinaryExpression() {
        delete left;
        delete right;
    }

    void generateCode(std::vector<std::string>& code) override;
};

// Variable reference
class Variable : public Expression {
public:
    std::string name;

    Variable(const std::string& n) : name(n) {}

    void generateCode(std::vector<std::string>& code) override;
};

// Statement node types
class AssignmentStatement : public Statement {
public:
    std::string variable;
    Expression* value;

    AssignmentStatement(const std::string& var, Expression* val)
        : variable(var), value(val) {
    }

    ~AssignmentStatement() {
        delete value;
    }

    void generateCode(std::vector<std::string>& code) override;
};

// Function declaration
class FunctionDeclaration : public ASTNode {
public:
    std::string name;
    std::string returnType;
    std::vector<std::pair<std::string, std::string>> parameters;  // (type, name)
    std::vector<Statement*> body;

    FunctionDeclaration(const std::string& n, const std::string& rt)
        : name(n), returnType(rt) {
    }

    ~FunctionDeclaration() {
        for (auto stmt : body) {
            delete stmt;
        }
    }

    void generateCode(std::vector<std::string>& code) override;
};

// Declaration node
class Declaration : public ASTNode {
public:
    virtual ~Declaration() {}
};

// Variable declaration
class VariableDeclaration : public Declaration {
public:
    std::string type;
    std::string name;
    Expression* initialValue;  // Can be nullptr

    VariableDeclaration(const std::string& t, const std::string& n, Expression* init = nullptr)
        : type(t), name(n), initialValue(init) {
    }

    ~VariableDeclaration() {
        delete initialValue;
    }

    void generateCode(std::vector<std::string>& code) override;
};

// Implementation of virtual functions (to avoid linker errors)
inline void BinaryExpression::generateCode(std::vector<std::string>& code) {
    // Implementation will be provided in a separate .cpp file
}

inline void Variable::generateCode(std::vector<std::string>& code) {
    // Implementation will be provided in a separate .cpp file
}

inline void AssignmentStatement::generateCode(std::vector<std::string>& code) {
    // Implementation will be provided in a separate .cpp file
}

inline void FunctionDeclaration::generateCode(std::vector<std::string>& code) {
    // Implementation will be provided in a separate .cpp file
}

inline void VariableDeclaration::generateCode(std::vector<std::string>& code) {
    // Implementation will be provided in a separate .cpp file
}

#endif // AST_H
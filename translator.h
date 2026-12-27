#pragma once

#include <charconv>
#include <cmath>
#include <cstddef>
#include <cctype>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

template<class T>
class Vector {
    std::vector<T> data;
public:
    Vector() = default;
    explicit Vector(std::size_t n, const T& value = T{}) : data(n, value) {}
    void push_back(const T& value) { data.push_back(value); }
    void pop_back() {
        if (empty()) throw std::out_of_range("Пустой вектор");
        data.pop_back();
    }
    T& at(std::size_t i) { return data.at(i); }
    const T& at(std::size_t i) const { return data.at(i); }
    T& operator[](std::size_t i) { return at(i); }
    const T& operator[](std::size_t i) const { return at(i); }
    T& back() { return at(size() - 1); }
    const T& back() const { return at(size() - 1); }
    std::size_t size() const noexcept { return data.size(); }
    std::size_t capacity() const noexcept { return data.capacity(); }
    bool empty() const noexcept { return data.empty(); }
    void clear() noexcept { data.clear(); }
    void resize(std::size_t n, const T& value = T{}) { data.resize(n, value); }
    bool operator==(const Vector& other) const { return data == other.data; }
    bool operator!=(const Vector& other) const { return !(*this == other); }
};

template<class T>
class Stack {
    Vector<T> items;
public:
    void push(const T& value) { items.push_back(value); }
    T pop() {
        T value = top();
        items.pop_back();
        return value;
    }
    T& top() { return items.back(); }
    const T& top() const { return items.back(); }
    bool empty() const noexcept { return items.empty(); }
    std::size_t size() const noexcept { return items.size(); }
    void clear() noexcept { items.clear(); }
    bool operator==(const Stack& other) const { return items == other.items; }
    bool operator!=(const Stack& other) const { return !(*this == other); }
};

template<class T>
class Queue {
    Vector<T> buffer;
    std::size_t head = 0, count = 0;

    std::size_t index(std::size_t offset) const {
        return (head + offset) % capacity();
    }
    void check() const {
        if (empty()) throw std::out_of_range("Пустая очередь");
    }
public:
    explicit Queue(std::size_t n = 8) : buffer(n ? n : 1) {}
    std::size_t capacity() const noexcept { return buffer.size(); }
    std::size_t size() const noexcept { return count; }
    bool empty() const noexcept { return count == 0; }
    void clear() noexcept { head = count = 0; }
    void push(T value) {
        if (count == capacity()) {
            // При расширении переносим элементы в порядке извлечения.
            Vector<T> larger(count ? 2 * count : 1);
            for (std::size_t i = 0; i < count; ++i)
                larger[i] = buffer[index(i)];
            buffer = std::move(larger);
            head = 0;
        }
        buffer[index(count)] = std::move(value);
        ++count;
    }
    T pop() {
        T value = front();
        head = index(1);
        --count;
        return value;
    }
    T& front() { check(); return buffer[head]; }
    const T& front() const { check(); return buffer[head]; }
    T& back() { check(); return buffer[index(count - 1)]; }
    const T& back() const { check(); return buffer[index(count - 1)]; }
};

class Translator {
    std::string expression;

    static int priority(char op) {
        switch (op) {
            case '+': case '-': return 1;
            case '*': case '/': return 2;
            case '~': return 3;
            case '^': return 4;
            default: return 0;
        }
    }

    static double apply(char op, double left, double right) {
        switch (op) {
            case '+': return left + right;
            case '-': return left - right;
            case '*': return left * right;
            case '/':
                if (right == 0) throw std::domain_error("Деление на ноль");
                return left / right;
            case '^': return std::pow(left, right);
            default: throw std::invalid_argument("Неизвестная операция");
        }
    }

public:
    enum class TokenType { NUMBER, OPERATOR, LPAREN, RPAREN };
    struct Token {
        TokenType type = TokenType::NUMBER;
        double value = 0;
        char op = 0;
        Token() = default;
        explicit Token(double x) : value(x) {}
        Token(TokenType kind, char symbol) : type(kind), op(symbol) {}
    };

    Translator() = default;
    explicit Translator(const std::string& expr) : expression(expr) {}
    void setExpression(const std::string& expr) { expression = expr; }
    const std::string& getExpression() const noexcept { return expression; }
    double evaluate() const { return calculate(expression); }

    static Queue<Token> tokenize(const std::string& expr) {
        Queue<Token> tokens;
        bool needOperand = true;
        std::size_t depth = 0;
        for (std::size_t i = 0; i < expr.size();) {
            char c = expr[i];
            auto error = [i](const char* reason) {
                return std::invalid_argument(std::string(reason) + " (позиция " +
                                             std::to_string(i + 1) + ")");
            };
            if (std::isspace(static_cast<unsigned char>(c))) {
                ++i;
                continue;
            }
            if ((c >= '0' && c <= '9') || c == '.') {
                if (!needOperand) throw error("Пропущен оператор");
                double x;
                auto result = std::from_chars(expr.data() + i, expr.data() + expr.size(), x);
                if (result.ec != std::errc{}) throw error("Некорректное число");
                tokens.push(Token(x));
                i = result.ptr - expr.data();
                needOperand = false;
                continue;
            }
            if (c == '(') {
                if (!needOperand) throw error("Перед скобкой нужен оператор");
                ++depth;
                tokens.push(Token(TokenType::LPAREN, c));
            } else if (c == ')') {
                if (!depth) throw error("Лишняя закрывающая скобка");
                if (needOperand) throw error("Ожидалось число или выражение");
                --depth;
                tokens.push(Token(TokenType::RPAREN, c));
            } else if (priority(c) && c != '~') {
                if (needOperand) {
                    if (c == '-') tokens.push(Token(TokenType::OPERATOR, '~'));
                    else if (c != '+') throw error("Ожидался операнд");
                } else {
                    tokens.push(Token(TokenType::OPERATOR, c));
                    needOperand = true;
                }
            } else {
                throw error("Недопустимый символ");
            }
            ++i;
        }
        if (depth) throw std::invalid_argument("Не закрыта скобка");
        if (needOperand) throw std::invalid_argument("Ожидался операнд в конце формулы");
        return tokens;
    }

    static Queue<Token> toPostfix(Queue<Token> input) {
        Queue<Token> output;
        Stack<Token> ops;
        while (!input.empty()) {
            Token t = input.pop();
            if (t.type == TokenType::NUMBER) {
                output.push(t);
            } else if (t.type == TokenType::RPAREN) {
                while (!ops.empty() && ops.top().type != TokenType::LPAREN)
                    output.push(ops.pop());
                if (ops.empty()) throw std::invalid_argument("Лишняя скобка");
                ops.pop();
            } else {
                // Префиксный минус не вытесняет степень в выражении 2^-3.
                if (t.type == TokenType::OPERATOR && t.op != '~') {
                    while (!ops.empty() && ops.top().type == TokenType::OPERATOR) {
                        int prev = priority(ops.top().op), next = priority(t.op);
                        if (prev < next || (prev == next && t.op == '^')) break;
                        output.push(ops.pop());
                    }
                }
                ops.push(t);
            }
        }
        while (!ops.empty()) {
            if (ops.top().type == TokenType::LPAREN)
                throw std::invalid_argument("Не закрыта скобка");
            output.push(ops.pop());
        }
        return output;
    }

    static std::string formatPostfix(Queue<Token> tokens) {
        std::string out;
        while (!tokens.empty()) {
            Token t = tokens.pop();
            if (!out.empty()) out += ' ';
            if (t.type == TokenType::NUMBER) {
                char buf[64];
                auto result = std::to_chars(buf, buf + sizeof buf, t.value, std::chars_format::general);
                out.append(buf, result.ptr);
            } else {
                out += t.op;
            }
        }
        return out;
    }

    static std::string toPostfixString(const std::string& expr) {
        return formatPostfix(toPostfix(tokenize(expr)));
    }

    static double evaluatePostfix(Queue<Token> tokens) {
        Stack<double> values;
        while (!tokens.empty()) {
            Token t = tokens.pop();
            if (t.type == TokenType::NUMBER) {
                values.push(t.value);
                continue;
            }
            if (t.type != TokenType::OPERATOR || values.size() < (t.op == '~' ? 1u : 2u))
                throw std::invalid_argument("Некорректная ОПЗ");
            double right = values.pop();
            double value = t.op == '~' ? -right : apply(t.op, values.pop(), right);
            if (std::isnan(value)) throw std::domain_error("Нет действительного результата");
            if (!std::isfinite(value)) throw std::overflow_error("Бесконечный результат");
            values.push(value);
        }
        if (values.size() != 1) throw std::invalid_argument("Некорректная ОПЗ");
        return values.pop();
    }

    static double calculate(const std::string& expr) {
        return evaluatePostfix(toPostfix(tokenize(expr)));
    }
};

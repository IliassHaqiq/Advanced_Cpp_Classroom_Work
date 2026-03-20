#include <iostream>
#include <string>

using namespace std;

template<typename T>
class Stack {
private:
    struct Node {
        T data;
        Node* next;
        Node(T value) : data(value), next(nullptr) {}
    };
    
    Node* topNode;
    int size;

public:
    Stack() : topNode(nullptr), size(0) {}
    ~Stack() {
        while (!isEmpty()) {
            pop();
        }
    }
    
    void push(T value) {
        Node* newNode = new Node(value);
        newNode->next = topNode;
        topNode = newNode;
        size++;
    }
    T pop() {
        if (isEmpty()) {
            throw runtime_error("Stack is empty - cannot pop");
        }   
        Node* temp = topNode;
        T value = temp->data;
        topNode = topNode->next;
        delete temp;
        size--;
        return value;
    }
    T top() const {
        if (isEmpty()) {
            throw runtime_error("Stack is empty - cannot get top");
        }
        return topNode->data;
    }
    bool isEmpty() const {
        return topNode == nullptr;
    }
    int getSize() const {
        return size;
    }
    
    void clear() {
        while (!isEmpty()) {
            pop();
        }
    }
};

class ExpressionValidator {
private:
    Stack<char> parenthesesStack;
    
public:
    bool isValidExpression(const string& expression) {
        parenthesesStack.clear();
        
        for (char c : expression) {
            if (c == '(' || c == '[' || c == '{') {
                parenthesesStack.push(c);
            }
            else if (c == ')' || c == ']' || c == '}') 
            {
                if (parenthesesStack.isEmpty()) {
                    return false;
                }
                
                char top = parenthesesStack.top();
                parenthesesStack.pop();
                if ((c == ')' && top != '(') ||
                    (c == ']' && top != '[') ||
                    (c == '}' && top != '{')) {
                    return false; 
                }
            }
        }
        return parenthesesStack.isEmpty();
    }
    void analyzeExpression(const string& expression) {
        cout << "\n=== Analyse de l'expression: " << expression << " ===" << endl;
        
        if (isValidExpression(expression)) {
            cout << "L'expression est VALIDE - toutes les parenthèses sont correctement équilibrées." << endl;
        } else {
            cout << "L'expression est INVALIDE - problème avec les parenthèses." << endl;
        }
        
        int openParen = 0, closeParen = 0;
        int openBracket = 0, closeBracket = 0;
        int openBrace = 0, closeBrace = 0;
        
        for (char c : expression) {
            switch (c) {
                case '(': openParen++; break;
                case ')': closeParen++; break;
                case '[': openBracket++; break;
                case ']': closeBracket++; break;
                case '{': openBrace++; break;
                case '}': closeBrace++; break;
            }
        }
        
        cout << "Détail des parenthèses:" << endl;
        cout << "  Parenthèses (): " << openParen << " ouvertes, " << closeParen << " fermées" << endl;
        cout << "  Crochets []: " << openBracket << " ouverts, " << closeBracket << " fermés" << endl;
        cout << "  Accolades {}: " << openBrace << " ouvertes, " << closeBrace << " fermées" << endl;
    }
};

int main() {
    ExpressionValidator validator;
    string expression;
    
    cout << "=== VALIDATEUR D'EXPRESSIONS AVEC PILE ===" << endl;
    cout << "Ce programme vérifie si les parenthèses dans une expression sont correctement équilibrées." << endl;
    cout << "Types de parenthèses supportées: (), [], {}" << endl;
    cout << "\nExemples d'expressions à tester:" << endl;
    cout << "  - ((5+6)*2+2))  (invalide - parenthèse fermante en trop)" << endl;
    cout << "  - ((5+2)-(2+4)))  (invalide - parenthèse fermante en trop)" << endl;
    cout << "  - ((5+6)*2+2)  (valide)" << endl;
    cout << "  - ((5+2)-(2+4))  (valide)" << endl;
    
    while (true) {
        cout << "\n" << string(50, '-') << endl;
        cout << "Entrez une expression (ou 'quit' pour quitter): ";
        getline(cin, expression);
        
        if (expression == "quit" || expression == "exit") {
            cout << "Au revoir!" << endl;
            break;
        }
        
        if (expression.empty()) {
            cout << "Veuillez entrer une expression valide." << endl;
            continue;
        }
        validator.analyzeExpression(expression);
    }
    
    return 0;
}
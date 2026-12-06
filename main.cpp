#include <iostream>
#include <fstream>
#include <string>
#include <regex>
using namespace std;

void printToken(ofstream &out, string type, string token,
                int lineNo, int columnNo)
{
    cout << type << ": " << token
         << " | Line: " << lineNo
         << " | Column: " << columnNo << endl;

    out << type << ": " << token
        << " | Line: " << lineNo
        << " | Column: " << columnNo << endl;
}

// Update line and column numbers
void updatePosition(string token, int &lineNo, int &columnNo)
{
    for (char c : token)
    {
        if (c == '\n')
        {
            lineNo++;
            columnNo = 1;
        }
        else
        {
            columnNo++;
        }
    }
}

int main()
{
    ifstream in("input.txt");
    ofstream out("output.txt");

    if (!in)
    {
        cout << "File not found!";
        return 0;
    }

    string input, line;

    while (getline(in, line))
        input += line + "\n";

    // Regular Expressions
    regex space("^\\s+");
    regex library("^#include[ \\t]*[<\"]([^<>\"]+)[>\"]");
    regex singleComment("^//[^\\n]*");
    regex multiComment("^/\\*[\\s\\S]*?\\*/");
    regex str("^\"[^\"]*\"");
    regex chr("^'([^'\\\\\\s]|\\\\.)'");
    regex boolean("^(true|false)");
    regex hex("^0[xX][0-9a-fA-F]+");
    regex octal("^0[0-7]+");
    regex exponent("^[0-9]+\\.?[0-9]*[eE][+-]?[0-9]+");
    regex floating("^[0-9]+\\.[0-9]+");
    regex number("^[0-9]+");
    regex identifier("^[a-zA-Z_][a-zA-Z0-9_]*");
    regex function("^[a-zA-Z_][a-zA-Z0-9_]*[ \\t]*\\([^()]*\\)");
    regex assign("^(\\+=|-=|\\*=|/=|%=|=(?!=))");
    regex relational("^(==|!=|>=|<=|>|<)");
    regex logical("^(\\&\\&|\\|\\||!)");
    regex arithmetic("^(\\+\\+|--|[+*/%-])");
    regex symbol("^[(){}(),;:]");

    string keywords[] =
    {
        "int", "float", "double", "char", "void",
        "if", "else", "switch", "case", "for",
        "while", "do", "break", "continue", "return",
        "class", "struct", "enum", "typedef", "using",
        "public", "private", "protected", "static",
        "const", "volatile", "mutable",
        "async", "await", "throw", "try", "catch",
        "finally", "import", "export", "module",
        "include", "require"
    };

    int i = 0, lineNo = 1, columnNo = 1;

    while (i < input.size())
    {
        string s = input.substr(i), token, type;
        smatch m;

        // Skip spaces
        if (regex_search(s, m, space))
        {
            token = m.str();

            updatePosition(token, lineNo, columnNo);

            i += token.size();
            continue;
        }

        // Library file
        if (regex_search(s, m, library))
        {
            type = "LIBRARY_FILE";

            string fullToken = m.str();
            token = m[1];

            printToken(out, type, token, lineNo, columnNo);

            updatePosition(fullToken, lineNo, columnNo);

            i += fullToken.size();

            continue;
        }
        else if (regex_search(s, m, singleComment))
            type = "SINGLE_LINE_COMMENT";

        else if (regex_search(s, m, multiComment))
            type = "MULTI_LINE_COMMENT";

        else if (regex_search(s, m, str))
            type = "STRING_LITERAL";

        else if (regex_search(s, m, chr))
            type = "CHAR_LITERAL";

        else if (regex_search(s, m, boolean))
            type = "BOOLEAN_LITERAL";

        else if (regex_search(s, m, hex))
            type = "INTEGER_HEX";

        else if (regex_search(s, m, octal))
            type = "INTEGER_OCTAL";

        else if (regex_search(s, m, exponent))
            type = "EXPONENT_NUMBER";

        else if (regex_search(s, m, floating))
            type = "FLOAT_NUMBER";

        else if (regex_search(s, m, number))
            type = "INTEGER_DECIMAL";

        else if (regex_search(s, m, function))
        {
            token = m.str();

            if (token.find('"') != string::npos)
            {
                type = "IDENTIFIER";
                token = token.substr(0, token.find('('));
            }
            else
                type = "FUNCTION";
        }

        else if (regex_search(s, m, identifier))
        {
            type = "IDENTIFIER";
            token = m.str();

            for (string k : keywords)
                if (token == k)
                    type = "KEYWORD";
        }

        else if (regex_search(s, m, assign))
            type = "ASSIGNMENT_OPERATOR";

        else if (regex_search(s, m, relational))
            type = "RELATIONAL_OPERATOR";

        else if (regex_search(s, m, logical))
            type = "LOGICAL_OPERATOR";

        else if (regex_search(s, m, arithmetic))
            type = "ARITHMETIC_OPERATOR";

        else if (regex_search(s, m, symbol))
            type = "SYMBOL";

        else
        {
            token = input.substr(i, 1);

            printToken(out, "INVALID", token, lineNo, columnNo);

            updatePosition(token, lineNo, columnNo);

            i++;
            continue;
        }

        if (token.empty())
            token = m.str();

        printToken(out, type, token, lineNo, columnNo);

        updatePosition(token, lineNo, columnNo);

        i += token.size();
    }

    in.close();
    out.close();

    cout << "\nLexical Analysis Completed!";
    cout << "\nCheck output.txt";

    return 0;
}

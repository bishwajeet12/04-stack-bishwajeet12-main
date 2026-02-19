#include "ParenthesesMatch.h"
#include "Stack.h"

bool parenthesesMatch(const char* str)
{
    Stack<char> stack;

    for (int i = 0; str[i] != '\0'; i++)
    {
        char ch = str[i];

        // Opening brackets
        if (ch == '(' || ch == '{' || ch == '[')
        {
            stack.push(ch);
        }
        // Closing brackets
        else if (ch == ')' || ch == '}' || ch == ']')
        {
            // No opening bracket to match
            if (stack.empty())
            {
                return false;
            }

            char topChar = stack.top(); // get the top
            stack.pop();                // remove it

            if ((ch == ')' && topChar != '(') ||
                (ch == '}' && topChar != '{') ||
                (ch == ']' && topChar != '['))
            {
                return false;
            }
        }
    }

    // Stack must be empty at the end
    return stack.empty();
}

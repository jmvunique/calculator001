/*
   COMPLETE CALCULATOR PROGRAM
   Features:
   1. Command line calculator
   2. Supports +, -, *, /, ^ (exponent)
   3. Follows BODMAS/PEMDAS rules using Shunting Yard algorithm
   4. Handles parentheses
   5. Error checking and validation
   6. Maximum 80 characters input
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_INPUT_SIZE 85
#define MAX_OUTPUT_SIZE 1023
#define MAX_STACK_SIZE 100

/* ==================== DATA STRUCTURES ==================== */

/* Stack for numbers (double) */
typedef struct {
    double data[MAX_STACK_SIZE];
    int top;
} NumberStack;

/* Stack for operators (char) */
typedef struct {
    char data[MAX_STACK_SIZE];
    int top;
} OperatorStack;

/* Global stacks */
NumberStack num_stack;
OperatorStack op_stack;

/* ==================== FUNCTION PROTOTYPES ==================== */

/* Stack operations for numbers */
void num_stack_init(void);
void num_push(double value);
double num_pop(void);
int num_is_empty(void);
int num_is_full(void);

/* Stack operations for operators */
void op_stack_init(void);
void op_push(char op);
char op_pop(void);
int op_is_empty(void);
int op_is_full(void);

/* Calculator functions */
void remove_spaces(char *source);
int pre_validating_input_string(char *input, int flag);
int starting_operator_correction(char *input);
void prepend_string(char *s, const char *t);
int precedence(char op);
void reverse_polish(char *input, char *output);
double solve(char *pol_expr);

/* ==================== STACK IMPLEMENTATIONS ==================== */

/* Initialize number stack */
void num_stack_init(void) {
    num_stack.top = -1;
}

/* Push value onto number stack */
void num_push(double value) {
    if (num_is_full()) {
        printf("ERROR: Number stack overflow\n");
        return;
    }
    num_stack.data[++num_stack.top] = value;
}

/* Pop value from number stack */
double num_pop(void) {
    if (num_is_empty()) {
        printf("ERROR: Number stack underflow\n");
        return 0.0;
    }
    return num_stack.data[num_stack.top--];
}

/* Check if number stack is empty */
int num_is_empty(void) {
    return num_stack.top == -1;
}

/* Check if number stack is full */
int num_is_full(void) {
    return num_stack.top >= MAX_STACK_SIZE - 1;
}

/* Initialize operator stack */
void op_stack_init(void) {
    op_stack.top = -1;
}

/* Push operator onto stack */
void op_push(char op) {
    if (op_is_full()) {
        printf("ERROR: Operator stack overflow\n");
        return;
    }
    op_stack.data[++op_stack.top] = op;
}

/* Pop operator from stack */
char op_pop(void) {
    if (op_is_empty()) {
        printf("ERROR: Operator stack underflow\n");
        return '\0';
    }
    return op_stack.data[op_stack.top--];
}

/* Check if operator stack is empty */
int op_is_empty(void) {
    return op_stack.top == -1;
}

/* Check if operator stack is full */
int op_is_full(void) {
    return op_stack.top >= MAX_STACK_SIZE - 1;
}

/* ==================== UTILITY FUNCTIONS ==================== */

/* Remove spaces from input string */
void remove_spaces(char *source) {
    char *dest = source;
    while (*source) {
        if (*source != ' ') {
            *dest++ = *source;
        }
        source++;
    }
    *dest = '\0';
}

/* Pre-validate input string */
int pre_validating_input_string(char *input, int flag) {
    int length = strlen(input);
    int equal_to_count = 0;
    int left_parentheses = 0;
    int right_parentheses = 0;
    int i;

    /* Check maximum length */
    if (length > 80) {
        printf("ERROR: Please enter expression less than 80 characters\n");
        return 1;
    }

    /* Check empty input */
    if (length == 0) {
        printf("ERROR: Please enter an expression\n");
        return 1;
    }

    /* Check if expression ends with '=' (if flag is set) */
    if (flag) {
        if (input[length - 1] != '=') {
            printf("ERROR: Expression must end with an '=' sign\n");
            return 1;
        }
    }

    /* Check for invalid starting operators */
    if (input[0] == '/' || input[0] == '*' || input[0] == '^') {
        printf("ERROR: Invalid expression. Cannot start with '/', '*', or '^'\n");
        return 1;
    }

    /* Validate each character */
    for (i = 0; i < length; i++) {
        /* Count equals signs */
        if (input[i] == '=') {
            equal_to_count++;
        }

        /* Count parentheses */
        if (input[i] == '(') {
            left_parentheses++;
        }
        if (input[i] == ')') {
            right_parentheses++;
        }

        /* Check for multiple equals signs */
        if (equal_to_count > flag) {
            printf("ERROR: Cannot have more than one equal sign\n");
            return 1;
        }

        /* Check for consecutive operators */
        if (i > 0 && (input[i] == '+' || input[i] == '-' || input[i] == '*' ||
                      input[i] == '/' || input[i] == '^' || input[i] == '.')) {
            if (input[i-1] == '+' || input[i-1] == '-' || input[i-1] == '*' ||
                input[i-1] == '/' || input[i-1] == '^' || input[i-1] == '.') {
                printf("ERROR: Consecutive operators at position %d\n", i);
                return 1;
            }
        }

        /* Check for invalid characters */
        if (!isdigit(input[i]) && input[i] != '+' && input[i] != '-' &&
            input[i] != '*' && input[i] != '/' && input[i] != '^' &&
            input[i] != '=' && input[i] != '(' && input[i] != ')' &&
            input[i] != '.' && input[i] != ' ') {
            printf("ERROR: Invalid character '%c' at position %d\n", input[i], i);
            return 1;
        }

        /* Check for invalid decimal points */
        if (input[i] == '.') {
            if (i == 0 || !isdigit(input[i-1])) {
                printf("ERROR: Decimal point must follow a digit\n");
                return 1;
            }
            if (i == length-1 || !isdigit(input[i+1])) {
                printf("ERROR: Decimal point must be followed by a digit\n");
                return 1;
            }
        }
    }

    /* Check balanced parentheses */
    if (left_parentheses != right_parentheses) {
        printf("ERROR: Unbalanced parentheses\n");
        return 1;
    }

    return 0;
}

/* Check if expression starts with + or - */
int starting_operator_correction(char *input) {
    return (input[0] == '-' || input[0] == '+');
}

/* Prepend string t to string s */
void prepend_string(char *s, const char *t) {
    size_t len_t = strlen(t);
    size_t len_s = strlen(s);

    /* Check if we have enough space */
    if (len_t + len_s + 1 > MAX_INPUT_SIZE) {
        printf("ERROR: Expression too long after prepending\n");
        return;
    }

    /* Move original string to make space */
    memmove(s + len_t, s, len_s + 1);

    /* Copy the prefix */
    memcpy(s, t, len_t);
}

/* Get operator precedence */
int precedence(char op) {
    switch (op) {
        case '+':
        case '-':
            return 1;
        case '*':
        case '/':
            return 2;
        case '^':
            return 3;
        default:
            return 0;
    }
}

/* ==================== SHUNTING YARD ALGORITHM ==================== */

/* Convert infix to Reverse Polish Notation (postfix) */
void reverse_polish(char *input, char *output) {
    int i, j = 0;
    int length = strlen(input);

    /* Initialize stacks */
    op_stack_init();

    /* Clear output buffer */
    output[0] = '\0';

    for (i = 0; i < length; i++) {
        char current = input[i];

        /* Skip the equals sign */
        if (current == '=') {
            continue;
        }

        /* If it's a digit or decimal point */
        if (isdigit(current) || current == '.') {
            /* Add space before number if needed */
            if (j > 0 && output[j-1] != ' ') {
                output[j++] = ' ';
            }
            output[j++] = current;

            /* Add space after number if next char is not digit or decimal */
            if (i + 1 < length && !isdigit(input[i+1]) && input[i+1] != '.') {
                output[j++] = ' ';
            }
        }
        /* If it's an operator */
        else if (current == '+' || current == '-' || current == '*' ||
                 current == '/' || current == '^') {

            /* Handle operators with lower or equal precedence */
            while (!op_is_empty() && op_stack.data[op_stack.top] != '(' &&
                   precedence(op_stack.data[op_stack.top]) >= precedence(current)) {
                output[j++] = ' ';
                output[j++] = op_pop();
                output[j++] = ' ';
            }

            /* Push current operator */
            op_push(current);
        }
        /* If it's left parenthesis */
        else if (current == '(') {
            op_push(current);
        }
        /* If it's right parenthesis */
        else if (current == ')') {
            /* Pop until left parenthesis */
            while (!op_is_empty() && op_stack.data[op_stack.top] != '(') {
                output[j++] = ' ';
                output[j++] = op_pop();
            }

            /* Discard left parenthesis */
            if (!op_is_empty() && op_stack.data[op_stack.top] == '(') {
                op_pop();
            }
        }
    }

    /* Pop remaining operators */
    while (!op_is_empty()) {
        output[j++] = ' ';
        output[j++] = op_pop();
    }

    /* Null terminate the output */
    output[j] = '\0';
}

/* ==================== RPN SOLVER ==================== */

/* Solve Reverse Polish Notation expression */
double solve(char *pol_expr) {
    int i;
    double num = 0.0;
    double whole_part = 0.0;
    double decimal_part = 0.0;
    double decimal_place = 0.1;
    int in_decimal = 0;
    int in_number = 0;
    int length = strlen(pol_expr);

    /* Initialize number stack */
    num_stack_init();

    for (i = 0; i < length; i++) {
        char current = pol_expr[i];

        /* If it's a digit */
        if (isdigit(current)) {
            if (!in_number) {
                in_number = 1;
                whole_part = 0.0;
                decimal_part = 0.0;
                decimal_place = 0.1;
                in_decimal = 0;
            }

            if (!in_decimal) {
                whole_part = whole_part * 10.0 + (current - '0');
            } else {
                decimal_part = decimal_part + (current - '0') * decimal_place;
                decimal_place /= 10.0;
            }
        }
        /* If it's a decimal point */
        else if (current == '.') {
            in_decimal = 1;
        }
        /* If it's a space - end of number */
        else if (current == ' ' && in_number) {
            num_push(whole_part + decimal_part);
            in_number = 0;
            whole_part = 0.0;
            decimal_part = 0.0;
            in_decimal = 0;
        }
        /* If it's an operator */
        else if (current == '+' || current == '-' || current == '*' ||
                 current == '/' || current == '^') {

            /* Push last number if we're still in one */
            if (in_number) {
                num_push(whole_part + decimal_part);
                in_number = 0;
            }

            /* Get operands */
            double b = num_pop();
            double a = num_pop();
            double result = 0.0;

            /* Perform operation */
            switch (current) {
                case '+':
                    result = a + b;
                    break;
                case '-':
                    result = a - b;
                    break;
                case '*':
                    result = a * b;
                    break;
                case '/':
                    if (b == 0.0) {
                        printf("ERROR: Division by zero\n");
                        return 0.0;
                    }
                    result = a / b;
                    break;
                case '^':
                    result = pow(a, b);
                    break;
            }

            /* Push result back */
            num_push(result);
        }
    }

    /* Push last number if needed */
    if (in_number) {
        num_push(whole_part + decimal_part);
    }

    /* Return final result */
    if (num_is_empty()) {
        return 0.0;
    }

    return num_pop();
}

/* ==================== MAIN FUNCTION ==================== */

int main() {
    char input[MAX_INPUT_SIZE];
    char output[MAX_OUTPUT_SIZE];
    int ret_flag;

    printf("========== CALCULATOR ==========\n");
    printf("Enter expressions (max 80 chars)\n");
    printf("End with '=' sign\n");
    printf("Enter 'q' to quit\n");
    printf("===============================\n\n");

    while (1) {
        printf(">>> ");

        /* Get input */
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }

        /* Remove newline */
        input[strcspn(input, "\n")] = '\0';

        /* Check for quit command */
        if (tolower(input[0]) == 'q') {
            printf("Exiting calculator. Goodbye!\n");
            break;
        }

        /* Remove spaces */
        remove_spaces(input);

        /* Skip empty input */
        if (strlen(input) == 0) {
            continue;
        }

        /* Validate input */
        ret_flag = pre_validating_input_string(input, 1);
        if (ret_flag) {
            continue;
        }

        /* Handle expressions starting with + or - */
        if (starting_operator_correction(input)) {
            prepend_string(input, "0");
        }

        /* Convert to RPN */
        reverse_polish(input, output);

        /* Solve and display result */
        double result = solve(output);
        printf("Result: %lf\n", result);
    }

    return 0;
}

Recursive Descent Parser

Tokenize
NUMBER       e.g., 42, 3.14
STRING       e.g., "hello"
BOOLEAN      true | false
IDENTIFIER   variable names, e.g., x, y
PLUS         +
MINUS        -
MUL          *
DIV          /
AND          &&
OR           ||
NOT          !
LPAREN       (
RPAREN       )
LBRACE       {
RBRACE       }
END          end of input

Grammar Rule: Precedence Style to avoid left recursion in recursive descent
stat --> declar | if_stat | prin_stat
declar → "declare" IDENTIFIER ("=" expr)? ";"
if_stat → "if" "(" expr ")" block ("else" block)?
prin_stat → "print" "(" expr ")" ";"
block → "{" { stat }* "}"
identifier --> string

expr           → or_expr

or_expr        → and_expr { "||" and_expr }*
and_expr       → equality_expr { "&&" equality_expr }*
equality_expr  → relational_expr { ("==" | "!=") relational_expr }*
relational_expr→ additive_expr { ("<" | ">" | "<=" | ">=") additive_expr }*
additive_expr  → multiplicative_expr { ("+" | "-") multiplicative_expr }*
multiplicative_expr → unary_expr { ("*" | "/") unary_expr }*
unary_expr     → ("!" | "-") unary_expr | primary
primary        → NUMBER
                | STRING
                | BOOLEAN
                | IDENTIFIER
                | "(" expr ")"
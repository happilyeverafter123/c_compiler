#include <ctype.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// トークンの種類
typedef enum {
  TK_RESERVED, // 記号
  TK_IDENT, // 識別子
  TK_NUM, // 整数
  TK_EOF, // 入力の終わり
  TK_RETURN, // return文
} TokenKind;

typedef struct Token Token;

// トークン型
struct Token {
  TokenKind kind; // トークン型
  Token *next; // 次の入力トークン
  int val; // kindがTK_NUMの場合、その数値
  char *str; // トークン文字列
  int len; // トークン長
};

typedef enum {
  ND_ADD, // +
  ND_SUB, // -
  ND_MUL, // *
  ND_DIV, // /
  ND_ASSIGN, // =
  ND_EQ, // ==
  ND_NE, // !=
  ND_LT, // <
  ND_LE, // <=
  ND_RT, // >
  ND_RE, // >=
  ND_LVAR, // ローカル変数
  ND_NUM, // 整数
  ND_RETURN, // return文
} NodeKind;

typedef struct Node Node;

// 抽象構文木のノードの型
struct Node {
  NodeKind kind; // ノードの型
  Node *lhs; // 左辺
  Node *rhs; // 右辺
  int val; // kindがND_NUMの時だけ使う
  int offset; // kindがND_LVARの時だけ使う
};

typedef struct LVar LVar;

// ローカル変数の型
struct LVar {
  LVar *next; // 次の変数かNULL
  char *name; // 変数の名前
  int len;    // 名前の長さ
  int offset; // RBPからのオフセット
};

// ローカル変数
extern LVar *locals;

// 現在見ているトークン
extern Token *token;

// 入力
extern char *user_input;

//パース結果
extern Node *code[100];

void error(char *fmt, ...); 
void error_at(char *loc, char *fmt, ...);
Token *tokenize(char *p);
Node *expr(void);
void program();
void gen(Node *node);


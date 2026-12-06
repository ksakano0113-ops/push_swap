*This project has been created as part of the 42 curriculum by skenaki.*

# libft

## Description

**libft** は 42 Common Core の最初の課題です。C 標準ライブラリ（`libc`）の関数の一部と、
いくつかの便利な関数を自分で実装し、静的ライブラリ `libft.a` としてまとめることが目的です。
このライブラリは、標準ライブラリ関数の使用がほとんど禁止される 42 の今後の課題で再利用することを想定しています。

ライブラリは次の 3 つのパートに分かれています。

- **Part 1 – Libc 関数**：標準関数の再実装。元の関数と同じプロトタイプ・同じ動作で、名前の先頭に `ft_` を付けています。
- **Part 2 – 追加関数**：`libc` にない、または別の形で存在する便利な関数（文字列の分割・連結、数値から文字列への変換、ファイルディスクリプタへの出力など）。
- **Part 3 – 連結リスト**：`t_list` 構造体を使って連結リストを作成・操作する関数。

## Instructions

### 必要なもの

- C コンパイラ（`cc`）
- `make`（`Makefile` に書かれた手順を自動で実行するツール）
- `ar`

### 全体の流れ

`libft.a` ができて、それを自分のプログラムで使うまでの流れは次のとおりです。

```
ft_strlen.c ─┐  cc -c           ft_strlen.o ─┐  ar rcs
ft_strdup.c ─┼───────────────▶  ft_strdup.o ─┼──────────▶  libft.a
ft_atoi.c   ─┘  (1つずつ変換)    ft_atoi.o   ─┘  (1つに束ねる)
   ...                             ...

main.c + libft.a ──── cc ────▶ 実行ファイル（./my_program）
```

1. **コンパイル**：各 `.c` ファイルを `cc -c` で機械語のファイル（`.o`、オブジェクトファイル）に変換する。
2. **アーカイブ**：たくさんの `.o` を `ar` で 1 つのファイル `libft.a` に束ねる。
3. **リンク**：自分の `main.c` をコンパイルするときに `libft.a` を一緒に渡すと、必要な関数がプログラムに組み込まれる。

1 と 2 は `make` が自動でやってくれます。

### ステップ 1：ライブラリを作る

```bash
make        # libft.a を作成
make clean  # オブジェクトファイル（*.o）を削除
make fclean # オブジェクトファイルと libft.a を削除
make re     # すべて削除してから作り直す
```

すべてのソースは `-Wall -Wextra -Werror` を付けてコンパイルされます。
`make` を実行すると、内部では次のようなコマンドが順番に実行されます。

```bash
cc -Wall -Wextra -Werror -c ft_isalpha.c -o ft_isalpha.o   # .c → .o（全ファイル分）
...
ar rcs libft.a ft_isalpha.o ft_isdigit.o ...                # .o を libft.a にまとめる
```

### ステップ 2：自分のプログラムから使う

自分のコードで `libft.h` をインクルードします。

```c
#include <stdio.h>
#include "libft.h"

int	main(void)
{
	char	*s;

	s = ft_strdup("Hello, 42!");
	if (!s)
		return (1);
	printf("%s (length: %zu)\n", s, ft_strlen(s));
	free(s);
	return (0);
}
```

`main.c` を `libft.a` と同じフォルダに置いた場合は、次のどちらかでコンパイルします。

```bash
# 方法 A：libft.a をそのまま指定する（いちばんわかりやすい）
cc -Wall -Wextra -Werror main.c libft.a -o my_program

# 方法 B：-L と -l を使う
cc -Wall -Wextra -Werror main.c -L. -lft -o my_program
```

方法 B のオプションの意味：

| オプション | 意味 |
|---|---|
| `-L.` | ライブラリを探す場所に `.`（今いるフォルダ）を追加する |
| `-lft` | `libft.a` を使う |

`main.c` が別のフォルダにある場合は、`libft.h` と `libft.a` の場所も指定します。

```bash
# 例：main.c があるフォルダから見て、libft が ../libft にある場合
cc -Wall -Wextra -Werror -I../libft main.c -L../libft -lft -o my_program
```

| オプション | 意味 |
|---|---|
| `-I../libft` | `#include "libft.h"` のヘッダーを `../libft` からも探す |
| `-L../libft` | `libft.a` を `../libft` から探す |

### ステップ 3：実行する

```bash
./my_program
# Hello, 42! (length: 10)
```

## ライブラリの説明

### Part 1 – Libc 関数

#### 文字の判定・変換（`<ctype.h>`）

| 関数 | 説明 |
|---|---|
| `ft_isalpha` | `c` がアルファベット（`a-z`、`A-Z`）かどうかを判定する。 |
| `ft_isdigit` | `c` が数字（`0-9`）かどうかを判定する。 |
| `ft_isalnum` | `c` がアルファベットまたは数字かどうかを判定する。 |
| `ft_isascii` | `c` が ASCII の範囲（0〜127）かどうかを判定する。 |
| `ft_isprint` | `c` がスペースを含む表示可能な文字（32〜126）かどうかを判定する。 |
| `ft_toupper` | 小文字を大文字に変換する。それ以外の値はそのまま返す。 |
| `ft_tolower` | 大文字を小文字に変換する。それ以外の値はそのまま返す。 |

#### メモリ操作（`<string.h>`、`<strings.h>`）

| 関数 | 説明 |
|---|---|
| `ft_memset` | `b` の先頭 `len` バイトをバイト値 `c` で埋める。 |
| `ft_bzero` | `s` の先頭 `n` バイトを 0 にする。 |
| `ft_memcpy` | `src` から `dst` へ `n` バイトコピーする（領域が重なってはいけない）。 |
| `ft_memmove` | `src` から `dst` へ `len` バイトコピーする。領域が重なっていても安全に動作する。 |
| `ft_memchr` | `s` の先頭 `n` バイトの中から、バイト値 `c` が最初に現れる位置を探す。 |
| `ft_memcmp` | 2 つのメモリ領域の先頭 `n` バイトを比較する。 |

#### 文字列操作（`<string.h>`）

| 関数 | 説明 |
|---|---|
| `ft_strlen` | 文字列の長さを返す（終端の `\0` は数えない）。 |
| `ft_strlcpy` | サイズ `dstsize` のバッファに文字列をコピーし、必ず `\0` で終端する。`src` の長さを返す。 |
| `ft_strlcat` | サイズ `dstsize` のバッファに文字列を連結し、必ず `\0` で終端する。作ろうとした文字列の長さを返す。 |
| `ft_strchr` | 文字列の中で文字 `c` が最初に現れる位置を探す。 |
| `ft_strrchr` | 文字列の中で文字 `c` が最後に現れる位置を探す。 |
| `ft_strncmp` | 2 つの文字列を最大 `n` 文字まで比較する。 |
| `ft_strnstr` | `haystack` の先頭 `len` 文字の中から、`needle` が最初に現れる位置を探す。 |

#### 変換・メモリ確保（`<stdlib.h>`）

| 関数 | 説明 |
|---|---|
| `ft_atoi` | 文字列の先頭部分を `int` に変換する（先頭の空白文字と、符号 1 つまでを許可）。 |
| `ft_calloc` | `size` バイトの要素 `count` 個分のメモリを確保し、0 で初期化する。 |
| `ft_strdup` | 文字列のコピーを新しく確保したメモリに作って返す。 |

### Part 2 – 追加関数

| 関数 | 説明 |
|---|---|
| `ft_substr` | `s` の `start` 番目から最大 `len` 文字を取り出した新しい文字列を返す。 |
| `ft_strjoin` | `s1` と `s2` を連結した新しい文字列を返す。 |
| `ft_strtrim` | `s1` の両端から `set` に含まれる文字を取り除いたコピーを返す。 |
| `ft_split` | 区切り文字 `c` で `s` を分割し、新しい文字列の配列（末尾は NULL）を返す。 |
| `ft_itoa` | `int` を新しく確保した文字列に変換する（負の数や `INT_MIN` にも対応）。 |
| `ft_strmapi` | `s` の各文字に（インデックスと一緒に）`f` を適用し、その結果からなる新しい文字列を返す。 |
| `ft_striteri` | `s` の各文字に（インデックスと一緒に）`f` を適用し、文字列をその場で書き換える。 |
| `ft_putchar_fd` | 文字 `c` をファイルディスクリプタ `fd` に出力する。 |
| `ft_putstr_fd` | 文字列 `s` をファイルディスクリプタ `fd` に出力する。 |
| `ft_putendl_fd` | 文字列 `s` と改行をファイルディスクリプタ `fd` に出力する。 |
| `ft_putnbr_fd` | 整数 `n` をファイルディスクリプタ `fd` に出力する。 |

### Part 3 – 連結リスト

`libft.h` で次の構造体を定義しています。`content` にはどんな型のデータでも入れられるよう `void *` を使い、`next` は次のノード（最後のノードなら `NULL`）を指します。

```c
typedef struct s_list
{
	void			*content;
	struct s_list	*next;
}	t_list;
```

| 関数 | 説明 |
|---|---|
| `ft_lstnew` | `content` を持つ新しいノードを確保して返す（`next` は `NULL`）。 |
| `ft_lstadd_front` | ノード `new` をリストの先頭に追加する。 |
| `ft_lstsize` | リストのノード数を返す（戻り値は `unsigned int`）。 |
| `ft_lstlast` | リストの最後のノードを返す。 |
| `ft_lstadd_back` | ノード `new` をリストの末尾に追加する。 |
| `ft_lstdelone` | `del` でノードの中身を解放し、ノード自体も解放する（次のノードは解放しない）。 |
| `ft_lstclear` | 指定したノード以降をすべて `del` と `free` で解放し、リストのポインタを `NULL` にする。 |
| `ft_lstiter` | リストの各ノードの中身に `f` を適用する。 |
| `ft_lstmap` | 各ノードの中身に `f` を適用した結果から新しいリストを作って返す。途中で確保に失敗したら、作りかけのリストを `del` で解放して `NULL` を返す。 |

### ファイル構成

```
.
├── Makefile
├── libft.h      # すべての関数のプロトタイプ
├── ft_*.c       # 1 ファイルにつき 1 関数
└── README.md
```

## Resources

- `man 3 <関数名>` — 元の libc 関数のマニュアル（例：`man 3 strlcpy`、`man 3 memmove`）。期待される動作の基準として使用
- [cppreference – C 標準ライブラリ](https://ja.cppreference.com/w/c)
- [GNU Make マニュアル](https://www.gnu.org/software/make/manual/make.html)
- [ar(1) – ライブラリアーカイブの作成・管理](https://man7.org/linux/man-pages/man1/ar.1.html)
- 42 の libft 課題 PDF と Norm（コーディング規約）

### AI の使用について

AI（Claude）をコードを書くためではなく学習の補助として使用しました（解答のコードは生成させていません）。

- **概念の理解**：元の libc 関数の動作や、C 言語の概念（ポインタ、`size_t`、`memmove` における領域の重なりなど）の説明。
- **デバッグの相談**：エラーコードを見てもわからない時はテストが失敗した理由についての相談
- **README**：この README の構成に関する相談と文章の下書きの手直し。



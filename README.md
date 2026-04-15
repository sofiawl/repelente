# CADUCO
## Caderno de Referência — Maratona de Programação · UFPR

---

## Template Base C++

Estrutura padrão para qualquer solução em maratona.

```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    cin.tie(0)->sync_with_stdio(0);
    // sua lógica aqui
}
```

| Flag | Uso |
|------|-----|
| `-O2` | Otimização — use sempre |
| `-g` | Depuração / valgrind |
| `-fsanitize=undefined,address` | Detecta UB e acesso fora dos limites em runtime |
| `-static` | Tempo de execução mais consistente |

> - `bits/stdc++.h` inclui todos os headers da STL de uma vez (GCC only)
> - `cin.tie(0)->sync_with_stdio(0)`: desvincula I/O — torna `cout`/`cin` muito mais rápidos
> - **NUNCA** misture `printf`/`scanf` com `cout`/`cin` após `sync_with_stdio(0)`
> - Sempre use `\n` em vez de `endl` (`endl` faz flush e é lento)

---

## Operações com Bits

Operações bitwise são O(1) e aparecem frequentemente em problemas de máscaras e subconjuntos.

| Função | Descrição |
|--------|-----------|
| `__builtin_popcount(x)` | Conta o número de 1s |
| `__builtin_ctzll(x)` | Conta zeros à direita (indefinido para x=0) |
| `std::__lg(x)` | Posição do bit mais significativo (indefinido para x=0) |
| `ffsll(x)` | Posição do 1º bit menos significativo, indexado em 1 |

```cpp
x << y           // x * 2^y
x >> y           // floor(x / 2^y)
x & (1 << i)     // verifica o bit i
x | (1 << i)     // liga o bit i
x & ~(1 << i)    // desliga o bit i
x ^ (1 << i)     // alterna o bit i
(1 << n) - 1     // todos os n bits ligados
x & (-x)         // bit menos significativo ligado (LSB)

// Operações de conjunto
1 << i           // conjunto {i}
~A               // complemento
A | B            // união
A & B            // interseção
A ^ B            // diferença simétrica
A & ~B           // subtração A sem B
```

> Use `bitset<N>` para operações AND/OR/XOR em O(N/64) — muito mais rápido que `vector<bool>`.
> Exemplos: PD com máscaras grandes, crivo, subconjuntos com N até ~10⁵.

---

## Estimativa de Complexidade

> **Regra de ouro:** ~10⁸ operações/segundo.

| n (tamanho da entrada) | Complexidade | Exemplo |
|------------------------|--------------|---------|
| ≤ 10–11 | O(n!), O(n⁶) | Enumerar permutações |
| ≤ 15–18 | O(2ⁿ · n²) | PD do Caixeiro-Viajante |
| ≤ 18–22 | O(2ⁿ · n) | PD com máscara de bits |
| ≤ 100 | O(n⁴) | PD com 3 dimensões + laço O(n) |
| ≤ 500 | O(n³) | Floyd-Warshall |
| ≤ 2×10³ | O(n² log n) | 2 laços + consulta em árvore |
| ≤ 5×10⁴ | O(n²) | Bubble/Selection/Insertion Sort |
| ≤ 10⁵ | O(n log² n) | Vetor de sufixos |
| ≤ 10⁶ | O(n log n) | Merge Sort, Árvore de Segmento |
| ≤ 10⁷ | O(n log log n) | Crivo de Eratóstenes |
| ≤ 10⁸ | O(n), O(log n), O(1) | Solução matemática |

---

## Janela Deslizante (Sliding Window)

**Exemplos de problemas:**
- Dado um rio com N medições diárias, qual a maior média em K dias consecutivos?
- Uma loja registra vendas horárias. Qual o maior faturamento em K horas?
- Dado um array de temperaturas, menor valor em cada período de K dias.

**Checklist de confirmação:**
- [ ] O problema envolve um intervalo contíguo de um array?
- [ ] O tamanho desse intervalo é fixo (sempre K elementos)?
- [ ] Preciso calcular algo para TODOS os intervalos possíveis?
- [ ] Uma solução O(n×k) daria TLE?

### Soma máxima em janela de tamanho K

> Quando usar: Subvetor contíguo de tamanho K com maior soma. O(n).

```cpp
int n, k; cin >> n >> k;
vector<ll> a(n); for (auto& x : a) cin >> x;

ll w = accumulate(a.begin(), a.begin()+k, 0LL), mx = w;
for (int i = k; i < n; i++) {
    w -= a[i-k]; w += a[i];
    mx = max(mx, w);
}
cout << mx;
```

*Exemplos: Maior média de k dias consecutivos / Subarray de tamanho fixo com maior soma*

### Mínimo de cada janela de tamanho K (Fila Mínima)

> Quando usar: Mínimo de cada subvetor de tamanho K em O(n). Usa deque monotônica.

```cpp
int n, k; cin >> n >> k;
vector<int> v(n); for (auto& x : v) cin >> x;

deque<int> q;
for (int i = 0; i < n; i++) {
    if (i >= k && !q.empty() && q.front() == v[i-k])
        q.pop_front();
    while (!q.empty() && q.back() > v[i])
        q.pop_back();
    q.push_back(v[i]);
    if (i+1 >= k) cout << q.front() << " ";
}
```

*Exemplos: Mínimo de todos os subvetores de tamanho k / Máximo deslizante (troque `>` por `<`)*

---

## Construindo uma Recursão

Estrutura base para montar qualquer recursão.

```cpp
// Tipo 1: RETORNO
tipo funcao(parametros) {
    if (caso_base) return valor_direto;
    tipo sub = funcao(parametros_menores);
    return combina(sub, algo_atual);
}

// Tipo 2: BACKTRACKING
void funcao(estado, parametros) {
    if (caso_base) { registra(estado); return; }
    for (cada opcao valida) {
        aplica(opcao, estado);
        funcao(estado, menor);
        desfaz(opcao, estado);
    }
}
```

> - Se você não consegue definir o caso base, pare e pense nisso primeiro
> - Confie na recursão: assuma que `funcao(n-1)` já retorna certo
> - Para n > ~10⁵ considere versão iterativa (limite de pilha)

---

## Enumerar Subconjuntos

**Exemplos de problemas:**
- Quais subgrupos de itens cabem numa mochila com capacidade W?
- De N ingredientes, quais combinações formam uma receita válida?
- Existe algum subconjunto cuja soma é exatamente K?

**Checklist de confirmação:**
- [ ] Preciso considerar todas as combinações possíveis?
- [ ] A ordem dos elementos NÃO importa?
- [ ] N ≤ 20~22 (O(2ⁿ) passa)?
- [ ] Para cada elemento: incluir ou não incluir?

### Enumeração com bitmask (iterativo)

> Quando usar: Enumera todos os 2ⁿ subconjuntos. O(2ⁿ · n).

```cpp
int n; cin >> n;
vector<int> v(n); for (auto& x : v) cin >> x;

for (int mask = 0; mask < (1 << n); mask++) {
    vector<int> sub;
    for (int i = 0; i < n; i++)
        if (mask & (1 << i)) sub.push_back(v[i]);
    // processa sub...
}
```

*Exemplos: Subset sum / Mochila com n ≤ 20*

### Enumeração recursiva (backtracking)

> Quando usar: Mais fácil de adicionar podas. O(2ⁿ).

```cpp
void subsets(vector<int>& v, int i, vector<int>& cur) {
    if (i == (int)v.size()) { /* processa */ return; }
    subsets(v, i+1, cur);
    cur.push_back(v[i]);
    subsets(v, i+1, cur);
    cur.pop_back();
}
```

*Exemplos: Subset sum com poda / Subconjuntos de tamanho k*

---

## Enumerar Permutações

**Exemplos de problemas:**
- De quantas formas N pessoas podem sentar em N cadeiras?
- Qual a ordem de visita a N cidades com menor custo total?
- Qual sequência de N tarefas minimiza o tempo de espera?

**Checklist de confirmação:**
- [ ] Preciso considerar todas as ordens possíveis?
- [ ] A ordem dos elementos IMPORTA?
- [ ] N ≤ 10~11 (O(n!) passa)?
- [ ] Cada elemento aparece no máximo uma vez?

### Permutações com `next_permutation` (STL)

> Quando usar: Gera todas as permutações em ordem lexicográfica. O(n! · n).

```cpp
int n; cin >> n;
vector<int> v(n); for (auto& x : v) cin >> x;
sort(v.begin(), v.end());
do {
    // processa v...
} while (next_permutation(v.begin(), v.end()));
```

*Exemplos: Testar todas as ordens de n elementos / Caixeiro viajante com n ≤ 10*

### Permutações recursivas (backtracking)

> Quando usar: Permite adicionar podas. O(n!).

```cpp
void perm(vector<int>& v, vector<bool>& usado,
          vector<int>& cur, int n) {
    if ((int)cur.size() == n) { /* processa */ return; }
    for (int i = 0; i < n; i++) {
        if (usado[i]) continue;
        cur.push_back(v[i]); usado[i] = true;
        perm(v, usado, cur, n);
        cur.pop_back(); usado[i] = false;
    }
}
```

*Exemplos: Caixeiro viajante com podas / Permutações com restrições*

---

## N-Rainhas

**Exemplos de problemas:**
- Coloque N rainhas num tabuleiro N×N sem que se ataquem.
- Conte formas de posicionar N peças sem conflito.
- Posicionar N itens com restrições de linha, coluna e diagonal.

**Checklist de confirmação:**
- [ ] Preciso posicionar peças em grid com restrições?
- [ ] Cada linha deve ter exatamente uma peça?
- [ ] Peças se atacam por linha, coluna e diagonais?
- [ ] N ≤ 15 (O(N!) passa)?

### N-Rainhas com backtracking

> Quando usar: Conta todas as soluções válidas com checagem O(1).

```cpp
int n, s;
vector<bool> q(1000), d1(1000), d2(1000);

void sol(int col) {
    if (col == n) { s++; return; }
    for (int r = 0; r < n; r++) {
        if (q[r] || d1[r+col] || d2[r-col+n-1]) continue;
        q[r] = d1[r+col] = d2[r-col+n-1] = true;
        sol(col+1);
        q[r] = d1[r+col] = d2[r-col+n-1] = false;
    }
}
// d1[r+col]:     diagonal principal
// d2[r-col+n-1]: diagonal secundária
// chamada: s = 0; sol(0); cout << s;
```

```
     c=0  c=1  c=2  c=3
    +----+----+----+----+
r=0 | .  | Q  | .  | .  |   d1: r+c  (diagonal \)
    +----+----+----+----+   mesma diagonal se r+c igual
r=1 | .  | .  | .  | Q  |
    +----+----+----+----+   d2: r-c+n-1  (diagonal /)
r=2 | Q  | .  | .  | .  |
    +----+----+----+----+
r=3 | .  | .  | Q  | .  |
    +----+----+----+----+
```

*Exemplos: Contar soluções das N-rainhas / N torres sem ataque*

---

## Matemática

### Progressão Aritmética (PA)

| | Fórmula | Descrição |
|---|---------|-----------|
| Termo geral | `aₙ = aₖ + r×(n−k)` | r: razão \| k: conhecido \| n: desejado |
| Soma | `Sₙ = n×(a₁+aₙ)/2` | soma dos n primeiros termos |

### Progressão Geométrica (PG)

| | Fórmula | Descrição |
|---|---------|-----------|
| Termo geral | `aₙ = aₖ × qⁿ⁻ᵏ` | q: razão \| k: conhecido \| n: desejado |
| Soma | `Sₙ = a₁×(qⁿ−1)/(q−1)` | válido para q ≠ 1 |

### Princípio da Inclusão-Exclusão

| | Fórmula |
|---|---------|
| \|A₁ ∪ … ∪ Aₙ\| | S₁ − S₂ + … + (−1)ⁿ⁺¹·Sₙ |
| 2 conjuntos | \|A∪B\| = \|A\|+\|B\|−\|A∩B\| |
| 3 conjuntos | \|A∪B∪C\| = \|A\|+\|B\|+\|C\|−\|A∩B\|−\|A∩C\|−\|B∩C\|+\|A∩B∩C\| |

---

## Busca Binária

**Exemplos de problemas:**
- Posição à esquerda ou à direita de valor em vetor ordenado.
- Contagem de ocorrências de valor em vetor ordenado.
- Posição de máximo/mínimo de função unimodal.
- Raiz quadrada de um número (método de bissecção).
- Muito mais, inclusive envolvendo números em ponto flutuante.

**Checklist de confirmação:**
- [ ] O espaço de busca é ordenado ou monótono?
- [ ] Consigo verificar uma resposta candidata rapidamente?
- [ ] Busca linear O(n) daria TLE?
- [ ] Quero o menor/maior valor que satisfaz uma condição?

### Posição depois do valor (`upper_bound` manual)

> Quando usar: Primeira posição após todas as ocorrências de `val`. O(log n).

```cpp
int n; while (cin >> n) {
    vector<int> v(n); for (int& x : v) cin >> x;
    int lo = 0, hi = n;
    while (lo < hi) {
        int mi = lo + (hi-lo) / 2;
        if (v[mi] <= 2) lo = mi + 1;
        else             hi = mi;
    }
    cout << lo;
}
// Entrada: 7 1 2 3 4 5 6 7  -> Saída: 2
// Entrada: 7 1 2 2 2 3 4 5  -> Saída: 4
```

*Exemplos: Posição após todas as ocorrências de val / Contagem de elementos ≤ val*

---

## Divisão e Conquista

**Exemplos de problemas:**
- Contar pares (i,j) com i<j e v[i]>v[j] em um array.
- Par de pontos mais próximo em N pontos 2D.
- Calcular potência xⁿ de forma eficiente.

**Checklist de confirmação:**
- [ ] O problema pode ser dividido em subproblemas do mesmo tipo?
- [ ] Os subproblemas são independentes?
- [ ] É possível combinar as soluções eficientemente?
- [ ] A solução simples seria O(n²) ou pior?

### Estrutura geral

```cpp
tipo div_conq(problema P) {
    if (P é pequeno) return solucao_direta(P);
    [P1, P2] = dividir(P);
    s1 = div_conq(P1);
    s2 = div_conq(P2);
    return combinar(s1, s2);
}
```

### Contar inversões com Merge Sort

> Quando usar: Conta pares (i,j) com i<j e v[i]>v[j]. O(n log n).

```cpp
ll merge_count(vector<int>& v, int lo, int hi) {
    if (hi - lo <= 1) return 0;
    int mid = (lo + hi) / 2;
    ll inv = merge_count(v, lo, mid)
           + merge_count(v, mid, hi);
    vector<int> tmp;
    int i = lo, j = mid;
    while (i < mid && j < hi) {
        if (v[i] <= v[j]) tmp.push_back(v[i++]);
        else { inv += mid - i; tmp.push_back(v[j++]); }
    }
    while (i < mid) tmp.push_back(v[i++]);
    while (j < hi)  tmp.push_back(v[j++]);
    for (int k = lo; k < hi; k++) v[k] = tmp[k-lo];
    return inv;
}
```

```
v = [0, 4, 1, 2, 2, 1, 3, 3, 4]

DIVIDIR:
        [0,4,1,2,2,1,3,3,4]
         /               \
    [0,4,1,2]        [2,1,3,3,4]
     /     \          /       \
  [0,4]  [1,2]     [2,1]   [3,3,4]

COMBINAR + contar inversões:
  [0,4]+[1,2]            -> [0,1,2,4]   inv=2
  [2]+[1]                -> [1,2]        inv=1
  [0,1,2,4]+[1,2,3,3,4] -> sorted       inv=3
Total: 6 inversões
```

---

## Árvore de Fenwick (BIT)

**Exemplos de problemas:**
- Atualização em posição e consulta de intervalo: `add(i,delta)` atualiza, `get(b)-get(a-1)` consulta [a,b].
- Atualização em intervalo e consulta em posição: `add(a,delta)` e `add(b+1,-delta)` atualizam [a,b].

**Checklist de confirmação:**
- [ ] Preciso de soma de prefixo com atualizações eficientes?
- [ ] Consultas e atualizações precisam ser O(log n)?
- [ ] Os índices são inteiros positivos em [1, N]?
- [ ] Uma solução O(n) por consulta daria TLE?

### BIT — Implementação

```cpp
vector<int> bit(N+1, 0); // indexado em 1

void add(int i, int delta) {
    for (; i < N; i += i & (-i))
        bit[i] += delta;
}

int get(int i) {
    int ans = 0;
    for (; i > 0; i -= i & (-i))
        ans += bit[i];
    return ans;
}

// Consulta intervalo [a, b]:
int query(int a, int b) { return get(b) - get(a-1); }

// Modo diferença: add(a,delta); add(b+1,-delta); get(i)->valor em i
// Modo padrão:    add(i,delta); get(b)-get(a-1)->soma [a,b]
```

```
BIT para n=8, v=[1,2,3,4,5,6,7,8]:
  i:     1  2  3   4  5   6  7   8
  LSB:   1  2  1   4  1   2  1   8
  bit:   1  3  3  10  5  11  7  36

  get(6): 6=0110 -> 4=0100 -> 0
    bit[6]+bit[4] = 11+10 = 21

  add(3,+1): 3=0011 -> 4=0100 -> 8=1000
    atualiza bit[3], bit[4], bit[8]

  [1000] bit[8] cobre [1..8]
  [0100] bit[4] [1..4]    [0110] bit[6] [5..6]
  [0010] bit[2] [0011] bit[3]   [0101] bit[5] [0111] bit[7]
  [0001] bit[1]
```

---

## Prova de Invariante

**Exemplos de problemas:**
- The Trip: N turistas gastaram valores diferentes, qual o mínimo de transferências para equilibrar?
- N servidores: qual o mínimo de transferências para minimizar (max − min)?

**Checklist de confirmação:**
- [ ] Existe uma quantidade total que nunca muda?
- [ ] O problema pede minimizar/maximizar uma diferença?
- [ ] É possível calcular o estado ótimo analiticamente?
- [ ] A solução pode ser derivada de t=total e n=grupos?

### Distribuição ótima com invariante (The Trip)

```cpp
// t=total, n=grupos
// Caso 1: t%n==0 -> todos com t/n, max-min=0
// Caso 2: p=t%n grupos com mb+1, resto com mb=t/n
// Derivação: t = p*(mb+1)+(n-p)*mb = n*mb+p  =>  mb=t/n

int n; cin >> n;
vector<int> m(n); for (auto& x : m) cin >> x;
int t = accumulate(m.begin(), m.end(), 0);
int mb = t / n, p = t % n, transf = 0;
for (int i = 0; i < n; i++) {
    if (p > 0) { transf += max(0, m[i]-(mb+1)); p--; }
    else        transf += max(0, m[i]-mb);
}
cout << transf;
```

---

## Algoritmos Gulosos

**Exemplos de problemas:**
- Troco com moedas em reais: menor número de moedas.
- Agendamento: maximizar tarefas sem sobreposição.
- Mochila fracionária: maximizar valor com capacidade limitada.

**Checklist de confirmação:**
- [ ] A escolha localmente ótima leva à solução global?
- [ ] O problema tem subestrutura ótima?
- [ ] Consigo provar que nunca precisarei desfazer uma escolha?
- [ ] Se não tiver certeza, prove por exchange argument ou use PD.

> **Como provar otimalidade:** compare com uma suposta solução ótima diferente. Mostre que pode modificá-la para ficar igual à sua sem piorar — ou que qualquer solução diferente é pior. Olhe o primeiro passo onde as soluções diferem.

### Troco guloso

```cpp
// Funciona para moedas do mundo real {1,5,10,25}
// NÃO funciona para conjuntos arbitrários
// Para moedas {1,3,4} e troco=6:
//   guloso: 4+1+1=3 moedas   ótimo: 3+3=2 moedas (falha!)
// Regra: moedas do mundo real -> guloso
//        conjunto arbitrário  -> Programação Dinâmica

int moedas[] = {25, 10, 5, 1};
int troco = 41, qtd = 0;
for (int m : moedas) { qtd += troco/m; troco %= m; }
cout << qtd; // 41 = 25+10+5+1 = 4 moedas
```

### Agendamento de tarefas (Interval Scheduling)

> Quando usar: Maximizar tarefas sem sobreposição. Escolher SEMPRE a que termina primeiro. O(n log n).

```cpp
// tasks = vetor de pares (end, start)
sort(tasks.begin(), tasks.end());
int count = 0, last_end = -1;
for (auto [end, start] : tasks) {
    if (start >= last_end) { count++; last_end = end; }
}
cout << count;
// ATENÇÃO: começar primeiro e menor duração NÃO funcionam
```

---

## Programação Dinâmica (PD)

**Exemplos de problemas:**
- Número mínimo de moedas para troco V.
- Mochila: maior valor com capacidade W e N itens.
- Maior subsequência crescente (LIS).
- Menor custo para transformar uma string em outra.

**Checklist de confirmação:**
- [ ] O problema pede ótimo ou contagem de formas?
- [ ] Posso dividir em subproblemas que se repetem?
- [ ] Subproblema maior depende de subproblemas menores?
- [ ] Backtracking puro daria TLE?

> **PD = recursão + memoização.** Resolva cada subproblema uma única vez. Top-down (recursivo com memo) ou bottom-up (tabela iterativa).

### Soma de prefixos

```cpp
int n; cin >> n;
vector<ll> a(n), pre(n+1, 0);
for (int i = 0; i < n; i++) cin >> a[i];
for (int i = 0; i < n; i++) pre[i+1] = pre[i] + a[i];
ll sum = pre[r+1] - pre[l]; // soma [l,r]

// i:    0  1  2  3  4  5  6
// v:    5  1  2  3  5  4  9
// pre:  0  5  6  8 11 16 20 29
// soma v[2..4] = pre[5]-pre[2] = 16-6 = 10
```

### Problema do Troco (PD)

```cpp
// troco(0)=0
// troco(v) = 1 + min(troco(v-x) para x em S com x<=v)

int moedas[] = {1, 3, 4};
vector<int> dp(V+1, INT_MAX); dp[0] = 0;
for (int v = 1; v <= V; v++)
    for (int m : moedas)
        if (m <= v && dp[v-m] != INT_MAX)
            dp[v] = min(dp[v], dp[v-m]+1);

// v:  0  1  2  3    (S=1,2,5)
// dp: 0  1  1  2
```

### Problema da Mochila 0/1

```cpp
// TOP-DOWN
int sol(int i, int cap) {
    if (i == n) return 0;
    if (memo[i][cap] != -1) return memo[i][cap];
    int res = sol(i+1, cap);
    if (cap >= itens[i].peso)
        res = max(res, sol(i+1,cap-itens[i].peso)+itens[i].valor);
    return memo[i][cap] = res;
}

// BOTTOM-UP (de trás pra frente garante uso 0/1)
vector<int> dp(W+1, 0);
for (int i = 0; i < n; i++)
    for (int w = W; w >= itens[i].peso; w--)
        dp[w] = max(dp[w], dp[w-itens[i].peso]+itens[i].valor);

// Exemplo n=4 W=53: mona(20,10000) urin(30,3302)
// banana(5,1200) camera(20,300) -> Saída: 13302
```

### Mochila Fracionária (Guloso)

> Quando usar: Pode pegar fração de cada item. **NÃO** funciona para mochila 0/1.

```cpp
struct Item { double razao; int peso; };
sort(itens.rbegin(), itens.rend(),
     [](Item a, Item b){ return a.razao > b.razao; });

double total = 0; int cap = W;
for (auto it : itens) {
    if (cap <= 0) break;
    int tomar = min(cap, it.peso);
    total += tomar * it.razao; cap -= tomar;
}
// W=5, itens 2/3, 3/4, 1/2: total=7.67
```

---

## Busca em Grafos

**Exemplos de problemas:**
- Menor número de movimentos para sair de um labirinto.
- Verificar se dois nós estão conectados em uma rede.
- Contar ilhas (componentes conexas) em uma grade.
- Detectar ciclos em um grafo de dependências.

**Checklist de confirmação:**
- [ ] O problema envolve nós e conexões entre eles?
- [ ] Preciso visitar todos os nós alcançáveis?
- [ ] Preciso da menor distância em número de arestas?
- [ ] Preciso contar componentes ou verificar conectividade?

### Classificação de Grafos

| Tipo | Descrição | Quando usar |
|------|-----------|-------------|
| Direcionado | Arestas têm sentido (u→v não implica v→u). | Dependências entre tarefas, fluxo de dados. |
| Não direcionado | Arestas são bidirecionais. | Rede de amizades, mapa de estradas. |
| Multigrafo | Múltiplas arestas entre o mesmo par de nós. | Rotas aéreas com voos diferentes. |
| Conectado | Todo par tem caminho entre si (não direcional). | Verificar integridade de rede. |
| Fort. conectado | Todo par (u,v) tem caminho u→v e v→u (direcional). | Ciclos de dependência em sistemas de build. |
| Frac. conectado | Conectado se ignorar a direção das arestas. | Grafo direcional com conectividade básica. |
| Árvore | Grafo conexo sem ciclos. N nós, N−1 arestas. | Hierarquia de pastas, árvore genealógica. |
| Floresta | Conjunto de árvores (sem ciclos, pode ser desconexo). | Componentes de floresta geradora mínima. |
| Arborescência | Árvore direcional com arestas apontando da raiz. | Árvore de busca, estrutura de herança. |
| Anti-arborescência | Árvore direcional com arestas apontando para a raiz. | Redução de dependências para ponto central. |
| Bipartido | Nós em 2 grupos; arestas só entre grupos diferentes. | Matching entre candidatos e vagas. |

### BFS — Busca em Largura

> Quando usar: Menor número de arestas entre `src` e todos os nós. O(V+E).

```cpp
vector<vector<int>> adj(n);
vector<int> dist(n, -1);
queue<int> q;
dist[src] = 0; q.push(src);
while (!q.empty()) {
    int u = q.front(); q.pop();
    for (int v : adj[u])
        if (dist[v] == -1) { dist[v] = dist[u]+1; q.push(v); }
}
// dist[v] = menor arestas src->v (-1 se inalcançável)
```

### DFS — Busca em Profundidade

> Quando usar: Componentes, ciclos, ordenação topológica. O(V+E).

```cpp
vector<vector<int>> adj(n);
vector<bool> vis(n, false);

void dfs(int u) {
    vis[u] = true;
    for (int v : adj[u]) if (!vis[v]) dfs(v);
}

// Contar componentes:
int comp = 0;
for (int i = 0; i < n; i++)
    if (!vis[i]) { dfs(i); comp++; }
```

### Contagem de vértices alcançáveis

```cpp
vector<bool> vis(n, false);
queue<int> q;
vis[src] = true; q.push(src); int count = 1;
while (!q.empty()) {
    int u = q.front(); q.pop();
    for (int v : adj[u])
        if (!vis[v]) { vis[v]=true; q.push(v); count++; }
}
cout << count;
// Exemplos: Tamanho da componente de um nó / Verificar se grafo é conexo (count == n?)
```

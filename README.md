# Integração de Hash Table com Binary Tree

### Sobre o projeto
- Estudo de Estrutura de Dados buscando um programa que equilibrasse velocidade de busca e memória alocada.
- O programa é capaz de adicionar e buscar por elementos bem como exibir como ficou disposto a árvore binária de determinado valor da tabela hash.
- A tabela hash é dinâmica, ou seja, começa com um baixo número de bytes alocados, mas esses são dobrados sempre que o fator de carga (bytes ocupados / bytes totais) supera 0,7. Isso ocorre com o intuito de
  possibilitar que o máximo possível de espaços da tabela hash estejam guardando apenas um elemento, entretanto, caso colisões ocorram, essas criarão uma árvore binária a partir do primeiro elemento posicionado
  no espaço hash, fazendo com que, no pior dos casos, o tempo de busca ainda seja O(log n).
- Totalmente feito na linguagem C.

<img src="https://github.com/user-attachments/assets/b2d6018b-b331-4f45-8478-2cd7bd68ed89" width="700px">

### Conceitos utilizados
- structs;
- ponteiros;
- recursão;
- hash table;
- binary tree search;

### Projeto final

<img width="700" alt="image" src="https://github.com/user-attachments/assets/feaac2f0-91f4-46ed-933e-252bbf9c6f1e" /> <br>
--------
<img width="700" alt="image" src="https://github.com/user-attachments/assets/5b92994f-4d1b-4ef0-830b-871c95ce5e78" />

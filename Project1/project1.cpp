#include <vector>
#include <iostream>
#include <map>

using namespace std;

typedef vector<vector<int>> matrix;

struct Combinacoes
{
    matrix m = {};
    int configs = 0;
};

matrix mat = {};

map<matrix, long int> configuracoes = {};

int linhas = 0;
int colunas = 0;

vector<int> escada = {};

// ----------------------------------------- //
int* coordenadas_do_prox_ponto(matrix&, int, int);
long int f(matrix&, int, int);
matrix SquareToZero(matrix&, int, int, int);
int getSquareSide(matrix&, int, int);
// ----------------------------------------- //

int main()
{
    int l, c;

  cin >> l;
  cin >> c;

  int a;

  for(int i=0; i < l; i++)
  {
    cin >> a;
    if(a<=c and a>0)
    {
      escada.push_back(a);
    }else if(a> c)
    {
        i--;
    }
  }

    if(escada.empty())
    {
        cout << 0 << endl;
        return 0;
    }

    linhas = escada.size();
    colunas = escada[linhas-1];

  // initialize vector
  for (int i = 0; i < linhas; i++)
  {
    vector<int> vec = {};
    for (int j = 0; j < colunas; j++)
    {
      if(j < escada[i]){
        vec.push_back(1);
      }else{
        vec.push_back(0);
      }
    }
    mat.push_back(vec);
  }

  cout << f(mat, 0, escada[0]-1) << endl;

  return 0;
}

long int f(matrix &m, int x, int y)
{
    
    if(configuracoes.find(m) != configuracoes.end())
    { 
        return configuracoes[m];
    }

    if(escada[linhas-1] == 0){
        return 0;
    }

    int side = getSquareSide(m, x, y);
    long int counter = 0;

    for(int i=side; i>0; i--)
    {
        matrix aux = SquareToZero(m, x, y, i);
        int *c = coordenadas_do_prox_ponto(aux, x, y);

        if(c == NULL || c[0] == linhas-1)
        {
            counter++;
        }
        else
        {       
            counter += f(aux, c[0], c[1]);
        }
    }
    
    configuracoes.insert({m, counter});
    return counter;
}



int* coordenadas_do_prox_ponto(matrix &m, int x, int y)
{
    int* arr = new int[2];

    for(int i=x; i<linhas; i++)
    {
        for(int j = escada[i]-1; j>=0; j--)
        {

            if(m[i][j] == 1)
            {
                arr[0] = i;
                arr[1] = j;


                return arr;
            }
        }
    }

    return NULL;
}


matrix SquareToZero(matrix &m, int x, int y, int side)
{
    matrix aux = m;
    
    for(int i=x; i< x+side; i++)
    {
        for(int j = y; j> y-side; j--)
        {
            aux[i][j] = 0;
        }
    }

    return aux;
}

int getSquareSide(matrix &m, int x, int y)
{
  int side = 0;
  for(int i=y; i>=0; i--)
  {
    if(m[x][i] == 0)
        break;
    side++;
  } 

return min(side, linhas-x);
}
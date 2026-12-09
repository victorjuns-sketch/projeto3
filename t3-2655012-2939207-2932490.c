#include "trabalho3.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#define RGB 3
#define BRANCO 255
#define PRETO 0


/*      Fatores para filtrar a imagem          */
#define FATOR 1
#define PIXELS 5
#define LIMPEZA 5

int comparaDouble(const void *a, const void *b) // comparação para o qsort() do stdlib
{
    if(*(double*)a==*(double*)b)
        return 0;
    else if(*(double*)a<*(double*)b)
        return -1;
    else
        return 1;
}
void limpaImagem(Imagem3C* img,int altura,int largura)
{
    int i, j, k, l, c,preto,canal;

    for(i=0; i<altura; i++)
    {
        for(j=0; j<largura; j++)
        {
            canal=0;
            for(c=0; c<RGB; c++) // calcula se é branco
            {
                if(img->dados[c][i][j]==BRANCO)
                    canal++;
            }

            if(canal==3) //se for branco
            {
                if( i-1>=0 && j-1>=0 && i+1<altura && j+1<largura ) //and não ultrapassar o vetor
                {
                    preto=0;                 //reinicia contador a cada pixel
                    for(k=i-1; k<i+2; k++)   // posiciona a origem e verifica os vizinhos
                    {
                        for(l=j-1; l<j+2; l++)
                        {
                            canal=0;
                            for(c=0; c<RGB; c++) // calcula se a vizinhança é preto
                            {
                                if(img->dados[c][k][l]==PRETO)
                                    canal++;
                            }

                            if(canal==3) //se for preto
                                preto++;
                        }
                    }
                    if(preto>=PIXELS)  //pinta imagem
                    {
                        for(c=0; c<RGB; c++)
                            img->dados[c][i][j]=PRETO;
                    }

                }
            }
        }
    }
}

void filtroImagem(Imagem3C* img, Imagem3C* bg)
{

    int i,j,k,l,tam,n,altura,largura;
    double v_rgb[RGB],*dif_img;
    double dif_total,lim,mediana,mad;

    altura=img->altura;
    largura=img->largura;
    tam=largura*altura;
    dif_img=malloc(img->altura*img->largura*sizeof(double));  // vetor pra armazenar o tamanho da imagem

    n=0;
    for(i=0; i<altura; i++)
    {
        for(j=0; j<largura; j++)
        {
            dif_total=0; // reseta pro proximo pixel

            for(k=0; k<RGB; k++)
            {
                v_rgb[k] = abs(img->dados[k][i][j]-bg->dados[k][i][j]);     // calcula variação diferença pra cada canal
                dif_total+=v_rgb[k]*v_rgb[k];                                   //acumula a soma dos quadrados
            }

            dif_total=sqrt(dif_total);      // calcula o modulo do vetor diferença

            if(n<tam)
            {
                dif_img[n]=dif_total;       //guarda a dififerença em cada pixel
                n++;
            }
        }
    }

    qsort(dif_img,tam,sizeof(double),comparaDouble);                             //ordena os valores em ordem crescente

    if(tam%2!=0)                                         // se for par pega o meio se não pega a media dos pontos centrais
        mediana=dif_img[tam/2];
    else
        mediana=(dif_img[tam/2]+dif_img[(tam/2)-1])/2;   // calcula mediana

    for(i=0; i<tam; i++)
        dif_img[i]=fabs(dif_img[i]-mediana);             // calcula o valor absoluto da diferença entre a mediana

    qsort(dif_img,tam,sizeof(double),comparaDouble);                             // ordena novamente pra calculo desvio absoluto mediano


    if(tam%2!=0)                                         // calcula mad
        mad=dif_img[tam/2];
    else
        mad=(dif_img[tam/2]+dif_img[(tam/2)-1])/2;

    lim=mediana+FATOR*1.4826*mad; //calcula o limite utilizando o desvio padrão

    free(dif_img);


    for(i=0; i<altura; i++)
    {
        for(j=0; j<largura; j++)
        {
            dif_total=0; // reseta pro proximo pixel

            for(k=0; k<RGB; k++)
            {
                v_rgb[k] = abs(img->dados[k][i][j]-bg->dados[k][i][j]); // calcula variação diferença pra cada canal
                dif_total+=v_rgb[k]*v_rgb[k]; //acumula a soma dos quadrados
            }

            dif_total=sqrt(dif_total); // calcula o modulo do vetor diferença


            if(dif_total>lim)           //se a diferença for grande o pixel muda para preto ou para branco
            {
                for(l=0; l<3; l++)
                    img->dados[l][i][j] = BRANCO;
            }
            else
            {
                for(l=0; l<3; l++)
                    img->dados[l][i][j] = PRETO;
            }
        }
    }

    for(i=0; i<LIMPEZA; i++)
        limpaImagem(img,altura,largura);


}

int separa_veiculo (int largura)
{
    int tipo_veiculo; /*0 = moto, 1 = veiculo medio, 2 = veigulo grande, 3 = veiculo gigante e 999 = não é veiculo*/


    if (largura <= 75)
        return 0;
    else if (largura <= 115)
        return 1;
    else if (largura <= 370)
        return 2;
    else
    {
        return 3;
    }
    return 999;
}

int contaVeiculos (Imagem3C* img, Imagem3C* bg, int contagem [N_TIPOS_DE_VEICULOS])
{

    int i,j,l,m,menorJ,maiorJ,tamanho;
    int preenchido = 0, tipo_veiculo;
    int menorI, maiorI;


    filtroImagem(img, bg);

    for (i = 0 ; i < 4 ; i++)
    {
        contagem[i] = 0;
    }

    //encontra o primeiro pixel branco
    int area = 0;

    for(i = 1; i < img->altura -1; i++)
    {
        for(j = 1; j < img->largura -1; j++)
        {

            if (img->dados[0][i][j] == BRANCO && (img->dados[0][i][j-1] == PRETO || img->dados[0][i-1][j] == PRETO))
            {
                maiorJ = j;
                menorJ = j;
                maiorI = i;
                menorI = i;

                l = i;
                m = j;
                tamanho = 0;
                preenchido = 0;
                while(!preenchido)
                {

                    if ( img -> dados[0][l][m + 1] == BRANCO)
                    {
                        img -> dados[0][l][m + 1] = PRETO;

                        if (m > maiorJ)
                            maiorJ = m+1;
                        if (m < menorJ)
                            menorJ = m-1;

                        preenchido++;
                    }

                    if ( img -> dados[0][l][m - 1] == BRANCO)
                    {
                        img -> dados[0][l][m - 1] = PRETO;
                        if (m > maiorJ)
                            maiorJ = m+1;
                        if (m < menorJ)
                            menorJ = m-1;

                        preenchido++;
                    }

                    if ( img -> dados[0][l + 1][m] == BRANCO)
                    {
                        img -> dados[0][l + 1][m] = PRETO;
                        if (l > maiorI)
                            maiorI = l+1;
                        if (l < menorI)
                            menorI = l-1;
                        preenchido++;
                    }

                    if ( img -> dados[0][l - 1][m] == BRANCO)
                    {
                        img -> dados[0][l - 1][m] = PRETO;
                        if (l > maiorI)
                            maiorI = l+1;
                        if (l < menorI)
                            menorI = l-1;
                        preenchido++;
                    }

                    if(preenchido == 0)
                    {
                        preenchido = 1;
                    }
                    else
                    {
                        preenchido = 0;
                    }

                    m++;
                    if(m%j == 0)
                        l++;
                }


                tamanho = maiorJ - menorJ; //descobre a largura do carro

                tipo_veiculo = separa_veiculo (maiorJ);

                if(tipo_veiculo < 4 && tamanho > 40 && tamanho < 700)
                {
                    contagem[tipo_veiculo]++; //aumenta no contador

                    printf("%d %d\n", menorJ, maiorJ);
                }
            }

        }

    }
    for(i = 0; i < 4 ; i++)
    {
        printf("%d ", contagem[i]);
    }
    printf("\n");

    salvaImagem3C(img,"teste_mediana.bmp");

    return *contagem;
}

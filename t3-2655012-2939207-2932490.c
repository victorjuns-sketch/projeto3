/*
Guilherme Silva 2655012
Thomaz 2939207
Victor 2932490
*/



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

typedef struct {

    int x;
    int y;

}cordenada;

//copiar isso aqui

typedef struct {

    int largura;
    int altura;

}veiculo;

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

int separa_veiculo (int largura, int altura)    //função que categoriza os veiculos
{
    veiculo moto, carro, caminhao, carreta;
    moto.largura = 57;      moto.altura = 23;       /*margem de erro =  +- 20*/
    carro.largura = 98;     carro.altura = 50;      /*margem de erro =  +- 50*/
    caminhao.largura = 240; caminhao.altura = 67;   /*margem de erro =  +- 60*/
    carreta.largura = 348;   carreta.altura = 70;   /*margem de erro =  +- 80*/

    int tipo_veiculo,area; /*0 = moto, 1 = veiculo medio, 2 = veigulo grande, 3 = veiculo gigante e 999 = não é veiculo*/

    area=largura*altura;
                        // se a largura, altura e área está dentro da margem de cada veículo
    if (((largura > moto.largura - 10 && largura < moto.largura + 10) && (altura > moto.altura - 10 && altura < moto.altura + 10)) && (area >= 50*20 && area< 90*40))
        return 0;
    else if (((largura > carro.largura - 50 && largura < carro.largura + 50) && (altura > carro.altura - 50 && altura < moto.altura + 50)) && (area>=90*40&&area<=197*59))
        return 1;
    else if (((largura > caminhao.largura - 60 && largura < caminhao.largura + 60) && (altura > caminhao.altura - 60 && altura < caminhao.altura + 60)) && (area >= 197*59 && area <= 350*70))
        return 2;
    else if (((largura > carreta.largura - 80 && largura < carreta.largura + 80) && (altura > carreta.altura - 80 && altura < carreta.altura + 80)) && (area>350*70))
        return 3;


    return 999;
}


    //função que retira veículos já contados da imagem
int limpa_veiculo(int largura,int altura,int maioJ,int menorJ,int menorI,int maiorI, Imagem3C* img)
{
    int i, j;

    for(i=menorI;i<maiorI;i++)
    {
        for(j=menorJ;j<maioJ;j++)
        {
             img->dados[0][i][j] = PRETO;
        }
    }
}


int contaVeiculos (Imagem3C* img, Imagem3C* bg, int contagem [N_TIPOS_DE_VEICULOS])
{
    int i,j,k;                  //indices de loop
    int tipo_veiculo,pos,soma_veiculo=0; //variaveis
    int menorJ, maiorJ, menorI, maiorI, largura, altura; //variaveis de posição e medidas

    cordenada *compara;

    compara=malloc(img->altura*img->largura*sizeof(cordenada));  // aloca compara de struct da qauntidade maxima de pixels da imagem


    filtroImagem(img, bg);

    for (i = 0 ; i < 4 ; i++){          //inicializa o vetor = 0
        contagem[i] = 0;
    }

    for(i = 0; i < img->altura; i++)
    {
        for(j = 0; j < img->largura; j++)
        {
            if (img->dados[0][i][j] == BRANCO) //encontra o primeiro pixel branco
            {
                pos=0;                         //posição do vetor
                k=1;                           //alimenta o vetor com os visinhos branco

                img->dados[0][i][j] = PRETO;   // pinta a origem de preto

                compara[pos].x=i;                //armazena as cordenadas de origem
                compara[pos].y=j;

                maiorJ=j;                      //seta as cordenadas para comparar
                menorJ=j;
                maiorI=i;
                menorI=i;

                while(k>pos)    //enquanto não verificar todos os vizinhos
                {
                    if(compara[pos].y + 1 < img->largura) //se não passarda imagem
                    {
                        if ( img -> dados[0][compara[pos].x][compara[pos].y + 1] == BRANCO) // verifica se pixel da direita é branco
                        {
                            compara[k].x=compara[pos].x;   //armazena no vetor para comparar no proximo loop
                            compara[k].y=compara[pos].y+1;
                            img -> dados[0][compara[k].x][compara[k].y] = PRETO;
                            if(maiorJ<compara[k].y)      //compara se é maior ou menor a cordenada
                                maiorJ=compara[k].y;
                            if(menorJ>compara[k].y)
                                menorJ=compara[k].y;
                            k++;                       // atualiza contador armazenador de cordenada
                        }
                    }

                    if(compara[pos].y - 1 >= 0)
                    {
                        if ( img -> dados[0][ compara[pos].x][compara[pos].y - 1] == BRANCO)
                        {
                            compara[k].x=compara[pos].x;
                            compara[k].y=compara[pos].y-1;
                            img -> dados[0][compara[k].x][compara[k].y] = PRETO;

                            if(maiorJ<compara[k].y)
                                maiorJ=compara[k].y;
                            if(menorJ>compara[k].y)
                                menorJ=compara[k].y;
                            k++;
                        }
                    }


                    if(compara[pos].x+1 < img->altura)
                    {
                        if ( img -> dados[0][ compara[pos].x+1][compara[pos].y] == BRANCO)
                        {
                            compara[k].x=compara[pos].x+1;
                            compara[k].y=compara[pos].y;
                            img -> dados[0][compara[k].x][compara[k].y] = PRETO;
                            if(maiorI<compara[k].x)
                                maiorI=compara[k].x;
                            if(menorI>compara[k].x)
                                menorI=compara[k].x;
                            k++;
                        }
                    }


                    if(compara[pos].x-1>=0)
                    {
                        if ( img -> dados[0][compara[pos].x-1][compara[pos].y] == BRANCO)
                        {
                            compara[k].x=compara[pos].x-1;
                            compara[k].y=compara[pos].y;
                            img -> dados[0][compara[k].x][compara[k].y] = PRETO;
                            if(maiorI<compara[k].x)
                                maiorI=compara[k].x;
                            if(menorI>compara[k].x)
                                menorI=compara[k].x;
                            k++;
                        }
                    }

                    pos++;
                }
                largura = maiorJ - menorJ; //descobre a largura do carro
                altura= maiorI - menorI;   //descobre a altura do carro

                tipo_veiculo = separa_veiculo (largura,altura);

                if(tipo_veiculo != 999)
                    contagem[tipo_veiculo]++; //aumenta no contador
            }
        }
    }
    free(compara); //desaloca o vetor struct das cordenada

    for(i=0;i<4;i++)
        soma_veiculo+=contagem[i];

    return soma_veiculo;
}

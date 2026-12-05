#include "trabalho3.h"
#include<stdlib.h>
#include <math.h>
#define RGB 3
#define FATOR 1.5
#define BRANCO 255
#define PRETO 0


void ordenaVetor (double* vetor,int tam)
{
    int i,j,posicao;
    double valor,menor;


    for(i=0;i<tam-1;i++)
    {
        valor=vetor[i];                  //compara com a posição atual
        posicao=i;                       //manter a posição fixa em caso de não ouver troca

        for(j=i+1;j<tam;j++)             //compara com as proximas posições
        {
            if(valor>=vetor[j])
               {
                    posicao=j;           //armazena a posição e o valor
                    valor=vetor[j];
               }
        }

        menor=valor;                     // armazena o menor valor

        vetor[posicao]= vetor[i];        //troca os valores
        vetor[i]=menor;
    }
}

void filtroImagem(Imagem3C* img, Imagem3C* bg){

    int i,j,k,l,tam,n;
    double v_rgb[RGB],*dif_img;
    double dif_total,lim,mediana,mad;

    tam=(double)img->altura*(double)img->largura;
    dif_img=malloc(img->altura*img->largura*sizeof(double));  // vetor pra armazenar o tamanho da imagem

    n=0;
    for(i=0;i<img->altura;i++)
    {
        for(j=0;j<img->largura;j++)
        {
            dif_total=0; // reseta pro proximo pixel

            for(k=0;k<RGB;k++)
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

    ordenaVetor(dif_img,tam);                             //ordena os valores em ordem crescente

    if(tam%2!=0)                                         // se for par pega o meio se não pega a media dos pontos centrais
        mediana=dif_img[tam/2];
    else
        mediana=(dif_img[tam/2]+dif_img[(tam/2)-1])/2;   // calcula mediana

    for(i=0;i<tam;i++)
        dif_img[i]=fabs(dif_img[i]-mediana);             // calcula o valor absoluto da diferença entre a mediana

    ordenaVetor(dif_img,tam);                            // ordena novamente pra calculo desvio absoluto mediano


    if(tam%2!=0)                                         // calcula mad
        mad=dif_img[tam/2];
    else
        mad=(dif_img[tam/2]+dif_img[(tam/2)-1])/2;

    lim=mediana+FATOR*1.4826*mad; //calcula o limite utilizando o desvio padrão

    free(dif_img);


   for(i=0;i<img->altura;i++)
    {
        for(j=0;j<img->largura;j++)
        {
            dif_total=0; // reseta pro proximo pixel

            for(k=0;k<RGB;k++)
            {
                v_rgb[k] = abs(img->dados[k][i][j]-bg->dados[k][i][j]); // calcula variação diferença pra cada canal
                dif_total+=v_rgb[k]*v_rgb[k]; //acumula a soma dos quadrados
            }

             dif_total=sqrt(dif_total); // calcula o modulo do vetor diferença


            if(dif_total>lim){          //se a diferença for grande o pixel muda para preto ou para branco
                for(l=0;l<3;l++)
                    img->dados[l][i][j] = BRANCO;
            }
            else{
                for(l=0;l<3;l++)
                    img->dados[l][i][j] = PRETO;
            }
        }
    }

    salvaImagem3C(img,"teste.bmp");
}

int contaVeiculos (Imagem3C* img, Imagem3C* bg, int contagem [N_TIPOS_DE_VEICULOS])
{
    int i,j,k;
    int largura_obj = 0, obj_continuo = 0;

    filtroImagem(img, bg);

    for(i = 0; i < img->altura ; i++){
        for(j = 0; j < img->largura ; j++){
            for(k = 0 ; k < 20 /*tamanho da moto*/ ; k++){
                if(img->dados[0][i][j] == BRANCO){
                    obj_continuo = 1;
                }
                else{
                    obj_continuo = 0;
                }
            }
            if(obj_continuo){
                /*magica para descobrir o tamanho do obj*/
            }

        }

    }


    return 0;

}
}

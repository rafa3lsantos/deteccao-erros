#include <iostream>
#include <iomanip>
#include <vector>
#include <regex>
#include <fstream>
#include <string>
#include <chrono>
using namespace std;

typedef struct {
    int hora;
    int minuto;
    int segundos;
} Horario;

typedef struct {
    int ano;
    int mes;
    int dia;
} Data;

typedef struct {
    Horario horario;
    Data data;
} Timestamp;

typedef struct {
    Timestamp timestamp;
    string sensor_id;
    string local;
    float valor_de_vibracao;
} Vibracao;

vector<Vibracao> registros_vibracao;

void intercalacao(vector<Vibracao> &v, vector<Vibracao> &vetorEsquerdo, vector <Vibracao> &vetorDireito, int n){

    int i = 0, j = 0, k = 0;

    while(i < vetorEsquerdo.size() && j < vetorDireito.size()){
        if(vetorEsquerdo[i].valor_de_vibracao <= vetorDireito[j].valor_de_vibracao){
            v[k++].valor_de_vibracao = vetorEsquerdo[i++].valor_de_vibracao;
        }
        else{
            v[k++].valor_de_vibracao = vetorDireito[j++].valor_de_vibracao;
        }
    }

    while(i < vetorEsquerdo.size()){
        v[k++].valor_de_vibracao = vetorEsquerdo[i++].valor_de_vibracao;
    }

    while(j < vetorDireito.size()){
        v[k++].valor_de_vibracao = vetorDireito[j++].valor_de_vibracao;
    }
}

void selection_sort(vector<Vibracao>& v, int n) {
    int menor = 0;
    Vibracao aux;
    for(int i = 0; i < n - 1; i++) {
        menor = i;
        for(int j = i + 1; j < n; j++) {
            if(v[j].valor_de_vibracao < v[menor].valor_de_vibracao) {
                menor = j;
            }
        }
        if(menor != i) {
            aux = v[i];
            v[i] = v[menor];
            v[menor] = aux;
        }
    }
}

void bubble_sort(vector<Vibracao>& v, int n) {
    Vibracao aux;
    bool trocou = false;
    for(int i = 0; i < n - 1; i++){
        for(int j = 0; j < n - 1 - i; j++){
            if(v[j].valor_de_vibracao > v[j + 1].valor_de_vibracao){
                aux = v[j];
                v[j] = v[j + 1];
                v[j + 1] = aux;
                trocou = true;
            }
        }
        if(!trocou){
            break;
        }
    }
}

void insertion_sort(vector<Vibracao>& v, int n) {
    Vibracao elementoAtual;
    int pos;
    
    for(int i = 1; i < n; i++){
        elementoAtual = v[i]; 
        pos = i;
        for(int j = i - 1; j >= 0 && v[j].valor_de_vibracao > elementoAtual.valor_de_vibracao; j--){
            v[j + 1] = v[j]; 
            pos = j;
        }   
        v[pos] = elementoAtual; 
    }
}

void merge_sort(vector<Vibracao> &v, int n) {
    if (n < 2) return;

    int meio = n / 2;
    vector<Vibracao> vetorEsquerdo(meio);
    vector<Vibracao> vetorDireito(n - meio);

    for (int i = 0; i < meio; ++i)
        vetorEsquerdo[i].valor_de_vibracao = v[i].valor_de_vibracao;
    for (int i = 0; i < n - meio; ++i)
        vetorDireito[i].valor_de_vibracao = v[meio + i].valor_de_vibracao;

    merge_sort(vetorEsquerdo, meio);
    merge_sort(vetorDireito, n - meio);

    intercalacao(v, vetorEsquerdo, vetorDireito, n);
}

void print_vetor(vector<Vibracao> &v){
    for(int i = 0; i < v.size(); ++i){
        cout << i << "o: " << v[i].valor_de_vibracao << " " << endl;
    }
    cout << endl;
}

int main() {

    fstream arquivoIN, arquivoOUT, relatorio;

    //              |ANO| |      MES     | |          DIAS          | |        HORA        | |  MINUTO  |  |SEGUNDOS|  |   SENSOR ID   | |LOCAL| |   VALOR VIBRACAO  |                                  
    regex padrao(R"((2025)-(0[1-9]|1[0-2])-(0[1-9]|[1-2][0-9]|3[0-1])T(0[0-9]|1[0-9]|2[0-3]):([0-5][0-9]):([0-5][0-9]);(SENSOR_[A-Z][0-9]);([^;]+);([0-9]+(\.[0-9]+)?)$)");    
    smatch grupos; 

    arquivoIN.open("../tensao_100k_versao_15.txt", ios::in);
    if(!arquivoIN.is_open()) {
        cout << "ERRO! Arquivo de entrada" << endl;
        return -1;
    }

    arquivoOUT.open("../vibracao_corrigida.txt", ios::out);
    if(!arquivoOUT.is_open()) {
        cout << "ERRO! Arquivo de saida" << endl;
        return -1;
    }

    string linha, valor_vibracao;
    Vibracao relatorio_vibracao;

    while(getline(arquivoIN, linha)) {
        if(regex_match(linha, grupos, padrao)) {

            float valorTemp = stof(grupos[9].str());

            if(valorTemp < 0.0 || valorTemp > 100.0) {
                continue; 
            }

            relatorio_vibracao.timestamp.data.ano = stoi(grupos[1].str());
            relatorio_vibracao.timestamp.data.mes = stoi(grupos[2].str());
            relatorio_vibracao.timestamp.data.dia = stoi(grupos[3].str());
            relatorio_vibracao.timestamp.horario.hora = stoi(grupos[4].str());
            relatorio_vibracao.timestamp.horario.minuto = stoi(grupos[5].str());
            relatorio_vibracao.timestamp.horario.segundos = stoi(grupos[6].str());
            relatorio_vibracao.sensor_id = grupos[7].str();
            relatorio_vibracao.local = grupos[8].str();
            relatorio_vibracao.valor_de_vibracao = stof(grupos[9].str());
            registros_vibracao.push_back(relatorio_vibracao);

            arquivoOUT << linha << endl;
        }
    }

    arquivoIN.close();
    arquivoOUT.close();

    //METODOS DE ORDENACAO

    int tam_vetor = registros_vibracao.size();

    vector<Vibracao> copia_selection = registros_vibracao;
    vector<Vibracao> copia_bubble = registros_vibracao;
    vector<Vibracao> copia_insertion = registros_vibracao;
    vector<Vibracao> copia_merge = registros_vibracao;

    // RELATORIO - Selection Sort

    relatorio.open("../relatorio_vibracao.txt");
    if(!relatorio.is_open()) {
        cout << "ERRO! Relatorio de Vibracao" << endl;
        return -1;
    }

    auto inicio = chrono::high_resolution_clock::now();
    selection_sort(copia_selection, tam_vetor);
    auto fim = chrono::high_resolution_clock::now();

    chrono::duration<double> tempo = fim - inicio;

    relatorio << "=== Selection Sort ===" << endl;
    relatorio << "Tempo: " << tempo.count() * 1000 << " ms" << endl;
    relatorio << "Maior vibracao detectada: " << int(copia_selection[copia_selection.size() - 1].valor_de_vibracao) << endl;
    relatorio << "Top 15 picos: " << endl;
    int j = 1;
    for(int i = tam_vetor - 1; i >= 0 && i >= tam_vetor - 15; i--) {
        relatorio << j << ") " 
                << fixed << setprecision(3) << copia_selection[i].valor_de_vibracao // Valor formatado
                << " | " << copia_selection[i].sensor_id 
                << " | " << copia_selection[i].local 
                << " | " 
                // IMPRESSÃO MANUAL DO TIMESTAMP (Campo por campo)
                << copia_selection[i].timestamp.data.ano << "-"
                << copia_selection[i].timestamp.data.mes << "-"
                << copia_selection[i].timestamp.data.dia << "T"
                << copia_selection[i].timestamp.horario.hora << ":"
                << copia_selection[i].timestamp.horario.minuto << ":"
                << copia_selection[i].timestamp.horario.segundos
                << endl;
                j++; 
    }
    relatorio << endl;

    // RELATORIO - BUBBLE SORT

    inicio = chrono::high_resolution_clock::now();
    bubble_sort(copia_bubble, tam_vetor);
    fim = chrono::high_resolution_clock::now();

    tempo = fim - inicio;

    relatorio << "=== Bubble Sort ===" << endl;
    relatorio << "Tempo: " << tempo.count() * 1000 << " ms" << endl;
    relatorio << "Maior vibracao detectada: " << int(copia_bubble[copia_bubble.size() - 1].valor_de_vibracao) << endl;
    relatorio << "Top 15 picos: " << endl;
    j = 1;
    for(int i = tam_vetor - 1; i >= 0 && i >= tam_vetor - 15; i--) {
        relatorio << j << ") " 
                << fixed << setprecision(3) << copia_bubble[i].valor_de_vibracao // Valor formatado
                << " | " << copia_bubble[i].sensor_id 
                << " | " << copia_bubble[i].local 
                << " | " 
                // IMPRESSÃO MANUAL DO TIMESTAMP (Campo por campo)
                << copia_bubble[i].timestamp.data.ano << "-"
                << copia_bubble[i].timestamp.data.mes << "-"
                << copia_bubble[i].timestamp.data.dia << "T"
                << copia_bubble[i].timestamp.horario.hora << ":"
                << copia_bubble[i].timestamp.horario.minuto << ":"
                << copia_bubble[i].timestamp.horario.segundos
                << endl;
                j++; 
    }
    relatorio << endl;

    // RELATORIO - INSERTION SORT

    inicio = chrono::high_resolution_clock::now();
    insertion_sort(copia_insertion, tam_vetor);
    fim = chrono::high_resolution_clock::now();

    tempo = fim - inicio;

    relatorio << "=== Insertion Sort ===" << endl;
    relatorio << "Tempo: " << tempo.count() * 1000 << " ms" << endl;
    relatorio << "Maior vibracao detectada: " << int(copia_insertion[copia_insertion.size() - 1].valor_de_vibracao) << endl;
    relatorio << "Top 15 picos: " << endl;
    j = 1;
    for(int i = tam_vetor - 1; i >= 0 && i >= tam_vetor - 15; i--) {
        relatorio << j << ") " 
                << fixed << setprecision(3) << copia_insertion[i].valor_de_vibracao // Valor formatado
                << " | " << copia_insertion[i].sensor_id 
                << " | " << copia_insertion[i].local 
                << " | " 
                // IMPRESSÃO MANUAL DO TIMESTAMP (Campo por campo)
                << copia_insertion[i].timestamp.data.ano << "-"
                << copia_insertion[i].timestamp.data.mes << "-"
                << copia_insertion[i].timestamp.data.dia << "T"
                << copia_insertion[i].timestamp.horario.hora << ":"
                << copia_insertion[i].timestamp.horario.minuto << ":"
                << copia_insertion[i].timestamp.horario.segundos
                << endl;
                j++;
    }
    relatorio << endl;

    // RELATORIO - MERGE SORT

    inicio = chrono::high_resolution_clock::now();
    merge_sort(copia_merge, tam_vetor);
    fim = chrono::high_resolution_clock::now();

    tempo = fim - inicio;

    relatorio << "=== Merge Sort ===" << endl;
    relatorio << "Tempo: " << tempo.count() * 1000 << " ms" << endl;
    relatorio << "Maior vibracao detectada: " << int(copia_merge[copia_merge.size() - 1].valor_de_vibracao) << endl;
    relatorio << "Top 15 picos: " << endl;
    j = 1;
    for(int i = tam_vetor - 1; i >= 0 && i >= tam_vetor - 15; i--) {
        relatorio << j << ") " 
                << fixed << setprecision(3) << copia_merge[i].valor_de_vibracao // Valor formatado
                << " | " << copia_merge[i].sensor_id 
                << " | " << copia_merge[i].local 
                << " | " 
                // IMPRESSÃO MANUAL DO TIMESTAMP (Campo por campo)
                << copia_merge[i].timestamp.data.ano << "-"
                << copia_merge[i].timestamp.data.mes << "-"
                << copia_merge[i].timestamp.data.dia << "T"
                << copia_merge[i].timestamp.horario.hora << ":"
                << copia_merge[i].timestamp.horario.minuto << ":"
                << copia_merge[i].timestamp.horario.segundos
                << endl; 
                j++;
    }  

    relatorio.close();

    return 0;
}
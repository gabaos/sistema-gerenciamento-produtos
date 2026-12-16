#pragma once
#include <iostream>
#include <fstream>
#include <cstring>

struct RegistroProduto {
    int codigo;
    char produto[51];
    double preco;
    int qtdEstoque;
};

class Produto {
private:
    char produto[51];
    int codigo;
    double preco;
    int qtdEstoque;

public:

    Produto() : codigo(0), preco(0), qtdEstoque(0) {
        produto[0] = '\0';
    }

    void cadastrarProduto() {

        std::cout << "Nome do produto: ";
        std::cin.ignore();
        std::cin.getline(produto, 51);

        std::cout << "Codigo: ";
        std::cin >> codigo;

        std::cout << "Preco: ";
        std::cin >> preco;

        std::cout << "Quantidade: ";
        std::cin >> qtdEstoque;

        RegistroProduto registro{};

        strncpy_s(registro.produto, produto, sizeof(registro.produto) - 1);
        registro.produto[sizeof(registro.produto) - 1] = '\0';

        registro.codigo = codigo;
        registro.preco = preco;
        registro.qtdEstoque = qtdEstoque;

        std::ofstream arquivo("Produtos.dat", std::ios::out | std::ios::app | std::ios::binary);

        if (!arquivo.is_open()) {
            std::cerr << "Erro ao abrir o arquivo para escrita!" << std::endl;
            return;
        }

        arquivo.write(reinterpret_cast<const char*>(&registro), sizeof(RegistroProduto));

        arquivo.close();
        std::cout << "Produto salvo com sucesso!\n";
    }

    void consultarProduto() {
        int codigoProcurado;

        std::cout << "Codigo do Produto: ";
        std::cin >> codigoProcurado;

        std::ifstream arquivo("Produtos.dat", std::ios::binary);

        if (!arquivo.is_open()) {
            std::cerr << "Erro ao abrir o arquivo para leitura!\n";
            return;
        }

        RegistroProduto temp;
        bool encontrado = false;

        while (arquivo.read(reinterpret_cast<char*>(&temp), sizeof(RegistroProduto))) {

            if (temp.codigo == codigoProcurado) {
                std::cout << "Produto encontrado!\n";
                std::cout << "Codigo: " << temp.codigo << std::endl;
                std::cout << "Nome: " << temp.produto << std::endl;
                std::cout << "Preco: " << temp.preco << std::endl;
                std::cout << "Quantidade em Estoque: " << temp.qtdEstoque << std::endl;

                encontrado = true;
                break;
            }

        }
        
        if (!encontrado) {
            std::cout << "Produto nao encontrado!\n";
        }
        arquivo.close();
    }

    void listarProdutos() {

        std::ifstream arquivo("Produtos.dat", std::ios::binary);

        if (!arquivo.is_open()) {
            std::cerr << "Erro ao abrir o arquivo para leitura!\n";
            return;
        }

        RegistroProduto temp;
        bool encontrou = false;

        while (arquivo.read(reinterpret_cast<char*>(&temp), sizeof(RegistroProduto))) {
            
            encontrou = true;

            std::cout << "------------------------------------------------------" << std::endl;
            std::cout << "Codigo: " << temp.codigo << std::endl;
            std::cout << "Nome: " << temp.produto << std::endl;
            std::cout << "Preco: " << temp.preco << std::endl;
            std::cout << "Quantidade em Estoque: " << temp.qtdEstoque << std::endl;
            std::cout << "------------------------------------------------------" << std::endl;
        }

        if (!encontrou) {
            std::cout << "Nenhum produto cadastrado!\n";
        }

        arquivo.close();
        }

    void atualizarProduto() {
        int codProcurado, opcao, novocod;
        int indice = 0;
        char novonome[51];
        bool cod = false;
        
            std::cout << "Digite o codigo do produto: " << std::endl;
            std::cin >> codProcurado;

            std::fstream arquivo("Produtos.dat", std::ios::in | std::ios::out | std::ios::binary);

            if (!arquivo.is_open()) {
                std::cerr << "Erro ao abrir o arquivo para leitura!\n";
                return;
            }

            RegistroProduto temp;

            while (arquivo.read(reinterpret_cast<char*>(&temp), sizeof(RegistroProduto))) {

                if (temp.codigo == codProcurado) {
                    cod = true;

                    do {
                        std::cout << "O que deseja atualizar?" << std::endl;
                        std::cout << "1 - Codigo do produto" << std::endl;
                        std::cout << "2 - Nome do produto" << std::endl;
                        std::cout << "3 - Preco do produto" << std::endl;
                        std::cout << "4 - Quantidade em Estoque" << std::endl;
                        std::cout << "0 - Voltar" << std::endl;
                        std::cout << "Escolha uma opcao: " << std::endl;
                        std::cin >> opcao;

                        switch (opcao) {
                        case 1: {
                            std::cout << "Novo codigo: " << std::endl;
                            std::cin >> novocod;

                            bool cogIgual = false;
                            int indiceVerificacao = 0;

                            RegistroProduto verificador;

                            arquivo.seekg(0);
                            while (arquivo.read(reinterpret_cast<char*>(&verificador), sizeof(RegistroProduto))) {
                                if (indiceVerificacao != indice) {
                                    if (novocod == verificador.codigo) {
                                        cogIgual = true;
                                        break;
                                    }
                                    
                                }
                                indiceVerificacao++;

                            }
                            
                            if (cogIgual == true) {
                                std::cout << "Codigo já usado por outro produto! Por Favor digite outro codigo!" << std::endl;
                            }
                            else {
                                temp.codigo = novocod;
                                arquivo.clear();
                                arquivo.seekp(indice * sizeof(RegistroProduto));
                                arquivo.write(reinterpret_cast<const char*>(&temp), sizeof(RegistroProduto));
                                if (arquivo.fail()) {
                                    std::cout << "Erro na atualização do produto!" << std::endl;
                                }
                                else {
                                    std::cout << "Codigo atualizado com sucesso!" << std::endl;

                                }
                            }
                                
                            break;
                        }
                        case 2: {
                            std::cout << "Novo nome: ";
                            std::cin.ignore();
                            std::cin.getline(novonome, 51);

                            bool nomeIgual = false;
                            int indiceVerificacao = 0;

                            RegistroProduto verificador;

                            arquivo.seekg(0);
                            while (arquivo.read(reinterpret_cast<char*>(&verificador), sizeof(RegistroProduto))) {
                                if (indiceVerificacao != indice) {
                                    if (std::strcmp(novonome, verificador.produto) == 0) {
                                        nomeIgual = true;
                                        break;
                                    }

                                }
                                indiceVerificacao++;

                            }

                            if (nomeIgual == true) {
                                std::cout << "Nome já usado por outro produto! Por Favor digite outro codigo!" << std::endl;
                            }
                            else {
                                strcpy_s(temp.produto, novonome);
                                arquivo.clear();
                                arquivo.seekp(indice * sizeof(RegistroProduto));
                                arquivo.write(reinterpret_cast<const char*>(&temp), sizeof(RegistroProduto));
                                if (arquivo.fail()) {
                                    std::cout << "Erro na atualização do produto!" << std::endl;
                                }
                                else {
                                    std::cout << "Nome atualizado com sucesso!" << std::endl;

                                }
                            }
                            break;
                        }
                        case 3: {
                            std::cout << "Novo preco: " << std::endl;
                            std::cin >> temp.preco;

                            bool valorPreco = false;
                            if (temp.preco < 0) {

                                valorPreco = true;
                            }

                            if (valorPreco == false) {
                                arquivo.clear();
                                arquivo.seekp(indice * sizeof(RegistroProduto));
                                arquivo.write(reinterpret_cast<const char*>(&temp), sizeof(RegistroProduto));
                                if (arquivo.fail()) {
                                    std::cout << "Erro na atualização do produto!" << std::endl;
                                }
                                else {
                                    std::cout << "Preco atualizado com sucesso!" << std::endl;

                                }
                            }
                            else {
                                std::cout << "Nao e possivel colocar valores negativos!" << std::endl;

                            }

                            break;
                        }

                        case 4: {
                            std::cout << "Nova quantidade em estoque: " << std::endl;
                            std::cin >> temp.qtdEstoque;

                            bool valorEstoque = false;
                            if (temp.qtdEstoque < 0) {

                                valorEstoque = true;
                            }

                            if (valorEstoque == false) {
                                arquivo.clear();
                                arquivo.seekp(indice * sizeof(RegistroProduto));
                                arquivo.write(reinterpret_cast<const char*>(&temp), sizeof(RegistroProduto));
                                if (arquivo.fail()) {
                                    std::cout << "Erro na atualização do produto!" << std::endl;
                                }
                                else {
                                    std::cout << "Quantidade em estoque atualizado com sucesso!" << std::endl;

                                }
                            }
                            else {
                                std::cout << "Nao e possivel colocar valores negativos!" << std::endl;

                            }
                            break;
                        }
                            
                        case 0:
                            std::cout << "Voltando ao menu anterior..." << std::endl;
                            break;

                        default:
                            std::cout << "Opcao invalida! Tente novamente." << std::endl;
                            break;
                        }

                    } while (opcao != 0);
                    break;
                }
                indice++;
            }

            if (!cod) {
                std::cout << "Produto nao encontrado!\n";
            }
    }

    void venderProduto() {
        int codProcurado;
        int qtdVender;

        std::cout << "Digite o codigo do produto: ";
        std::cin >> codProcurado;

        std::fstream arquivo("Produtos.dat", std::ios::binary | std::ios::in | std::ios::out);

        if (!arquivo.is_open()) {
            std::cerr << "Erro ao abrir o arquivo!\n";
            return;
        }

        RegistroProduto temp;
        int indice = 0;
        bool encontrado = false;

        while (arquivo.read(reinterpret_cast<char*>(&temp), sizeof(RegistroProduto))) {

            if (temp.codigo == codProcurado) {
                encontrado = true;

                if (temp.qtdEstoque < 1) {
                    std::cout << "Produto esgotado!" << std::endl;
                    arquivo.close();
                    return;
                }

                std::cout << "Produto encontrado!" << std::endl;
                std::cout << "Produto: " << temp.produto << std::endl;
                std::cout << "Quantidade em estoque: " << temp.qtdEstoque << std::endl;

                std::cout << "Quantidade que deseja vender: ";
                std::cin >> qtdVender;

                while (qtdVender > temp.qtdEstoque || qtdVender <= 0) {
                    std::cout << "Quantidade invalida! Digite novamente: ";
                    std::cin >> qtdVender;
                }

                temp.qtdEstoque  = temp.qtdEstoque - qtdVender;

                arquivo.clear();
                arquivo.seekp(indice * sizeof(RegistroProduto));

                arquivo.write(reinterpret_cast<const char*>(&temp), sizeof(RegistroProduto));

                if (arquivo.fail()) {
                    std::cout << "Erro na atualizacao do estoque!" << std::endl;
                }
                else {
                    std::cout << "Venda realizada com sucesso!" << std::endl;
                    std::cout << "Estoque restante: "
                        << temp.qtdEstoque << std::endl;
                }

                arquivo.close();
                return;
            }

            indice++;
        }

        if (!encontrado) {
            std::cout << "Produto nao encontrado!" << std::endl;
        }

        arquivo.close();
    }

};
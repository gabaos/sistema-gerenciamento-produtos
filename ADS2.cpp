#include <iostream>
#include "ADS2.h"

int main()
{
    Produto produto;
    int opcao;
    do {
        std::cout << "1 - Cadastrar produto" << std::endl;
        std::cout << "2 - Consultar produto" << std::endl;
        std::cout << "3 - Listar todos os produtos" << std::endl;
        std::cout << "4 - Atualizar produto" << std::endl;
        std::cout << "5 - vender produto" << std::endl;
        std::cout << "0 - Sair" << std::endl;
        std::cout << "Escolha uma das opcoes: " << std::endl;
        std::cin >> opcao;

        switch (opcao) {
        case 1:
      
            produto.cadastrarProduto();
            break;

        case 2:
            produto.consultarProduto();
            break;

        case 3:
            produto.listarProdutos();
            break;

        case 4:
            produto.atualizarProduto();
            break;

        case 5:
            produto.venderProduto();
            break;

        case 0:
            std::cout << "Saindo do programa..." << std::endl;
            break;

        default:
            std::cout << "Opcao invalida! Tente novamente." << std::endl;
            break;
        }

    } while (opcao != 0);
}

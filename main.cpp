#include <iostream>
#include <string>
#include <limits>
#include "caixaCantina.cpp"

// Função para limpar o buffer de entrada em caso de erro
static void limparBufferEntrada() {
    std::cin.clear(); // Limpa o estado de erro
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Descarta a entrada inválida
}

int main() {
    caixaCantina cantina;
    int opcao;

    do {
        std::cout << "\n=== SISTEMA DE CAIXA DA CANTINA ===\n";
        std::cout << "1. Cadastrar Produto\n";
        std::cout << "2. Listar Produtos\n";
        std::cout << "3. Iniciar Venda\n";
        std::cout << "4. Adicionar Item ao Carrinho\n";
        std::cout << "5. Fechar Venda\n";
        std::cout << "6. Sair\n";
        std::cout << "\nEscolha uma opcao: ";
        std::cin >> opcao;

        try {
            switch (opcao) {
                case 1: {
                    int codigo, estoque;
                    std::string nome;
                    double preco;

                    std::cout << "Digite o codigo do produto: ";
                    std::cin >> codigo;
                    std::cout << "Digite o nome do produto: ";
                    std::cin >> nome;
                    std::cout << "Digite o preco do produto: ";
                    std::cin >> preco;
                    std::cout << "Digite o estoque do produto: ";
                    std::cin >> estoque;

                    cantina.cadastrarProduto(codigo, nome, preco, estoque);
                    std::cout << "\nProduto cadastrado com sucesso.\n";
                    break;
                }
                case 2:
                    cantina.listarProdutos();
                    break;
                case 3:
                    cantina.iniciarVenda();
                    std::cout << "\nVenda iniciada com sucesso.\n";
                    break;
                case 4: {
                    int codigoProduto, quantidade;
                    std::cout << "Digite o codigo do produto: ";
                    std::cin >> codigoProduto;
                    std::cout << "Digite a quantidade: ";
                    std::cin >> quantidade;

                    cantina.adicionarItemAoCarrinho(codigoProduto, quantidade);
                    break;
                }
                case 5:
                    cantina.fecharVenda();
                    break;
                case 6:
                    std::cout << "Saindo do sistema.\n";
                    break;
                default:
                    std::cout << "Opcao invalida. Tente novamente.\n";
            }
        } catch (const std::exception& e) {
            std::cout << "Erro: " << e.what() << "\n";
            limparBufferEntrada();
        }

    } while (opcao != 6);

    return 0;
}
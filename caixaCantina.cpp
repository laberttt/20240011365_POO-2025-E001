#include <vector>
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include "produto.cpp"
#include "itemVenda.cpp"

class caixaCantina {

    private:

        // "Banco de dados" simples dos produtos disponíveis na cantina
        std::vector<produto> produtosDisponiveis;

        // Carrinho de compras atual
        std::vector<intemVenda> carrinhoCompras;

        // Vetor de itens vendidos 
        std::vector<intemVenda> itensVendidos;

        //Controle se existe uma venda em andamento
        bool vendaEmAndamento = false;

        // Métodos auxiliares internos

        // O código deve ser único entre os produtos, vamos verificar se ele já existe
        bool codigoProdutoExiste( int codigo ) const {
            for (const auto& prod : produtosDisponiveis) {
                if (prod.getcodigo() == codigo) {
                    return true;
                }
            }
            return false;
        }

        // Buscando um produto pelo código (para alterar estoque no fechamento)
        produto* buscarProdutoPorCodigo( int codigo ) {
            for (auto& prod : produtosDisponiveis) {
                if (prod.getcodigo() == codigo) {
                    return &prod;
                }
            }
            return nullptr; // Não encontrado
        }

        // Buscando um item pelo código (versão constante, so leitura)
        const produto* buscarProdutoPorCodigoConst( int codigo ) const {
            for (const auto& prod : produtosDisponiveis) {
                if (prod.getcodigo() == codigo) {
                    return &prod;
                }
            }
            return nullptr; // Não encontrado
        }

        // Procurando um item no carrinho para juntar quantidades do mesmo produto
        intemVenda* buscarItemNoCarrinho( int codigoProduto ) {
            for (auto& item : carrinhoCompras) {
                if (item.getCodigoProduto() == codigoProduto) {
                    return &item;
                }
            }
            return nullptr; // Não encontrado
        }

        // Soma quantas unidades de um produto já estão no carrinho para não vender mais que o estoque
        int quantidadeNoCarrinho( int codigoProduto ) {
            int total = 0;
            for (const auto& item : carrinhoCompras) {
                if (item.getCodigoProduto() == codigoProduto) {
                    total += item.getQuantidade();
                }
            }
            return total;
        }
    
    public:
        // Agora as funcionalidades obrigatórias da cantina

        void cadastrarProduto(int codigo, const std::string nome, double preco, int estoque) {
            // Verifica se o código do produto já existe
            if (codigoProdutoExiste(codigo)) {
                throw std::invalid_argument("\nCodigo do produto ja existe\n");
            }

            // Cria e adiciona o novo produto ao vetor
            produto novoProduto(codigo, nome, preco, estoque);
            produtosDisponiveis.push_back(novoProduto);
        }

        void listarProdutos() const {
            if (produtosDisponiveis.empty()) {
                std::cout << "\nNenhum produto cadastrado na cantina\n." << std::endl;
                return;
            }

            std::cout << "\n=== PRODUTOS ===\n";
            std::cout << std::left 
                      << std::setw(10) << "Codigo"
                      << std::setw(30) << "Nome"
                      << std::setw(10) << "Preco"
                      << std::setw(10) << "Estoque"
                      << "\n";
            std::cout << "-----------------------------------------------\n";

            for (const auto& prod : produtosDisponiveis) {
                std::cout << std::left 
                          << std::setw(10) << prod.getcodigo()
                          << std::setw(30) << prod.getnome()
                          << std::setw(10) << std::fixed << std::setprecision(2) << prod.getpreco()
                          << std::setw(10) << prod.getestoque()
                          << "\n";
            }
        }

        void iniciarVenda() {

            // Regra de negócio: não pode iniciar uma nova venda se já houver uma em andamento
            if (vendaEmAndamento) {
                throw std::logic_error("\nJa existe uma venda em andamento\n");
            }

            // Começa uma nova venda
            carrinhoCompras.clear(); // carrinho vazio
            vendaEmAndamento = true;

            std::cout << "\nVenda iniciada com sucesso.\n";
        }

        void adicionarItemAoCarrinho(int codigoProduto, int quantidade) {

            // Verifica se há uma venda em andamento
            if (!vendaEmAndamento) {
                throw std::logic_error("\nNenhuma venda em andamento. Inicie uma venda primeiro.\n");
            }

            // Verifica se a quantidade é positiva
            if (quantidade <= 0) {
                throw std::invalid_argument("\nQuantidade a adicionar deve ser positiva\n");
            }

            // Verifica se o produto existe
            produto* prod = buscarProdutoPorCodigo(codigoProduto);
            if (prod == nullptr) {
                throw std::invalid_argument("\nProduto com o codigo especificado nao existe\n");
            }

            // Verifica se há estoque suficiente (considerando o que já está no carrinho)
            int quantidadeNoCarrinhoAtual = quantidadeNoCarrinho(codigoProduto);
            if (quantidade + quantidadeNoCarrinhoAtual > prod->getestoque()) {
                throw std::invalid_argument("\nEstoque insuficiente para adicionar essa quantidade ao carrinho\n");
            }

            // Verifica se o item já está no carrinho para somar quantidades
            intemVenda* itemNoCarrinho = buscarItemNoCarrinho(codigoProduto);
            if (itemNoCarrinho != nullptr) {
                // Atualiza a quantidade existente no carrinho
                int novaQuantidade = itemNoCarrinho->getQuantidade() + quantidade;
                *itemNoCarrinho = intemVenda(codigoProduto, novaQuantidade);
            } else {
                // Adiciona um novo item ao carrinho
                intemVenda novoItem(codigoProduto, quantidade);
                carrinhoCompras.push_back(novoItem);
            }

            std::cout << "\nItem adicionado ao carrinho com sucesso.\n";
        }

        void fecharVenda() {

            // Verifica se há uma venda em andamento
            if (!vendaEmAndamento) {
                throw std::logic_error("\nNenhuma venda em andamento. Inicie uma venda primeiro.\n");
            }

            // Não pode fechar uma venda sem itens no carrinho
            if (carrinhoCompras.empty()) {
                throw std::logic_error("\nCarrinho de compras vazio. Adicione itens antes de fechar a venda.\n");
            }

            // Calcula o total da venda e emissão do cupom fiscal
            double totalVenda = 0.0;

            std::cout << "\n=== CUPOM FISCAL ===\n";
            std::cout << std::left 
                      << std::setw(10) << "Codigo"
                      << std::setw(30) << "Nome"
                      << std::setw(10) << "Preco Unit"
                      << std::setw(10) << "Quantidade"
                      << std::setw(10) << "Subtotal"
                      << "\n";
            std::cout << "---------------------------------------------------------------\n";

            // Calcula totais e imprime cada item
            for (const auto& item : carrinhoCompras) {
                const produto* prod = buscarProdutoPorCodigoConst(item.getCodigoProduto());
                if (prod != nullptr) {
                    double subtotal = prod->getpreco() * item.getQuantidade();
                    totalVenda += subtotal;

                    std::cout << std::left 
                              << std::setw(10) << prod->getcodigo()
                              << std::setw(30) << prod->getnome()
                              << std::setw(10) << std::fixed << std::setprecision(2) << prod->getpreco()
                              << std::setw(10) << item.getQuantidade()
                              << std::setw(10) << std::fixed << std::setprecision(2) << subtotal
                              << "\n";
                }
            }

            std::cout << "---------------------------------------------------------------\n";
            std::cout << std::left 
                      << std::setw(60) << "TOTAL DA VENDA:"
                      << std::setw(10) << std::fixed << std::setprecision(2) << totalVenda
                      << "\n";

            // Atualiza o estoque dos produtos vendidos
            for (const auto& item : carrinhoCompras) {
                produto* prod = buscarProdutoPorCodigo(item.getCodigoProduto());
                if (prod != nullptr) {
                    prod->consumirEstoque(item.getQuantidade());
                }
            }

            // Adiciona os itens do carrinho ao histórico de vendas
            itensVendidos.insert(itensVendidos.end(), carrinhoCompras.begin(), carrinhoCompras.end());
            

            // Finaliza a venda
            vendaEmAndamento = false;
            carrinhoCompras.clear();

            std::cout << "\nVenda fechada com sucesso e estoque atualizado.\n";
        }
        


};
#include <stdexcept>

class intemVenda {
    private:
        int codigoProduto;
        int quantidade;

    public:
        intemVenda(int codigoProduto, int quantidade)
            : codigoProduto(codigoProduto), quantidade(quantidade) {

            // O código do produto deve ser um número positivo
            if (codigoProduto <= 0) {
                throw std::invalid_argument("\nCodigo do produto deve ser um numero positivo\n");
            }

            // A quantidade vendida deve ser maior que zero
            if (quantidade <= 0) {
                throw std::invalid_argument("\nQuantidade vendida deve ser maior que zero\n");
            }
        }

        int getCodigoProduto() const { return codigoProduto; }
        int getQuantidade() const { return quantidade; }
};
#include <iostream>
#include <string>
#include <stdexcept>
#include <cctype>
using namespace std;

class produto
{
private: // Dados protegidos
    int codigo;
    std::string nome;
    double preco;
    int estoque;
public:
    produto(int codigo, const std::string nome, double preco, int estoque)
        : codigo(codigo), nome(nome), preco(preco), estoque(estoque) {

        // Os requisitos mínimos que o código pede:
        // Código do produto tem que ser um número positivo
        if (codigo <= 0) {
            throw std::invalid_argument("\nCodigo do produto deve ser um numero positivo\n");
        }

        // O nome dos produtos não pode ter menos que 3 caracteres
        if (nome.size() < 3) {
            throw std::invalid_argument("\nNome do produto deve ter pelo menos 3 caracteres\n");
        }

        // O preço de cada produto tem que ser maior que zero
        if (preco <= 0) {
            throw std::invalid_argument("\nPreco do produto deve ser maior que zero\n");
        }

        // O estoque tem que ser pelo menos 0 ou positivo
        if (estoque < 0) {
            throw std::invalid_argument("\nEstoque do produto não pode ser negativo\n");
        }

    }

    // Getters para acesso controlado aos dados
    int getcodigo() const { return codigo; }
    std::string getnome() const { return nome; }
    double getpreco() const { return preco; }
    int getestoque() const { return estoque; }

    // Agora aqui está o método de negócio para consumo do estoque
    // Não pode consumir mais do que o que existe
    void consumirEstoque(int quantidade) {

        // A quantidade tem que ser positiva
        if (quantidade <= 0) {
            throw std::invalid_argument("\nQuantidade a consumir deve ser positiva\n");
        }

        // Não vender uma quantidade maior que o estoque disponível
        if (quantidade > estoque) {
            throw std::invalid_argument("\nQuantidade a consumir excede o estoque disponível\n");
        }

        // Se tudo estiver certo aí consome o estoque
        estoque -= quantidade;
    }

    // Agora aqui está o método de negócio para adicionar ao estoque
    void adicionarEstoque(int quantidade) {

        // A quantidade tem que ser positiva
        if (quantidade <= 0) {
            throw std::invalid_argument("\nQuantidade a adicionar deve ser positiva\n");
        }

        // Se tudo estiver certo aí adiciona ao estoque
        estoque += quantidade;
    }

};
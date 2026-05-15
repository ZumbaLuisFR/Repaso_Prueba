#include "Libros.h"
#include <iostream>

Libros::Libros() : titulo(""), autor(""), isbn(""), disponible(true)
{
}

Libros::Libros(std::string t, std::string a, std::string i)
	: titulo(t), autor(a), isbn(i), disponible(true)
{
}

std::string Libros::getTitulo() const { return titulo; }
std::string Libros::getAutor() const { return autor; }
std::string Libros::getIsbn() const { return isbn; }
bool Libros::getDisponible() const { return disponible; }

void Libros::setTitulo(std::string t) { titulo = t; }
void Libros::setAutor(std::string a) { autor = a; }
void Libros::setIsbn(std::string i) { isbn = i; }

bool Libros::Entregar()
{
	if (!disponible) return false;
	disponible = false;
	return true;
}

void Libros::Devolver()
{
	disponible = true;
}

void Libros::Mostrar() const
{
	std::cout << "  - " << titulo << " (Autor: " << autor << ") - ISBN: " << isbn 
			  << " [" << (disponible ? "DISPONIBLE" : "NO DISPONIBLE") << "]" << std::endl;
}

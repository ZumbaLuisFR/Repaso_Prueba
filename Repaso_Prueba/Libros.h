#pragma once
#include <string>

class Libros
{
private:
	std::string titulo;
	std::string autor;
	std::string isbn;
	bool disponible;

public:
	Libros();
	Libros(std::string t, std::string a, std::string i);

	// Estos son los Getters
	std::string getTitulo() const;
	std::string getAutor() const;
	std::string getIsbn() const;
	bool getDisponible() const;

	// Estos son los Setters
	void setTitulo(std::string t);
	void setAutor(std::string a);
	void setIsbn(std::string i);

	// El Metodos visible
	bool Entregar();
	void Devolver();
	void Mostrar() const;
};

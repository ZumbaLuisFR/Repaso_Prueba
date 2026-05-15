#pragma once
#include <string>
#include "Libros.h"

class Usuario
{
private:
	int id;
	std::string nombre;
	Libros* libroAsignado;

public:
	Usuario();
	~Usuario();

	// los getters
	int getId() const;
	std::string getNombre() const;
	Libros* getLibro() const;

	// los metodos
	void Registrar(int id, std::string nombre);
	void AsignarLibro(Libros* libro);
	void Mostrar() const;
};

#include "Usuario.h"
#include <iostream>

Usuario::Usuario() : id(0), nombre(""), libroAsignado(nullptr)
{
}

Usuario::~Usuario()
{
}

int Usuario::getId() const { return id; }
std::string Usuario::getNombre() const { return nombre; }
Libros* Usuario::getLibro() const { return libroAsignado; }

void Usuario::Registrar(int usuarioId, std::string usuarioNombre)
{
	id = usuarioId;
	nombre = usuarioNombre;
}

void Usuario::AsignarLibro(Libros* libro)
{
	libroAsignado = libro;
}

void Usuario::Mostrar() const
{
	std::cout << "Usuario ID: " << id << " - Nombre: " << nombre << std::endl;
	if (libroAsignado != nullptr)
	{
		std::cout << "  Libro asignado: " << libroAsignado->getTitulo()
				  << " (" << libroAsignado->getAutor() << ")" << std::endl;
		std::cout << "  Disponible: " << (libroAsignado->getDisponible() ? "Si" : "No") << std::endl;
	}
	else
	{
		std::cout << "  Sin libro asignado." << std::endl;
	}
}

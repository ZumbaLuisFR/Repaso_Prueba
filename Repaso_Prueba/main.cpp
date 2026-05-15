#include <iostream>
#include <vector>
#include "Usuario.h"
#include "Libros.h"
#include <locale.h>

int main()
{
	std::setlocale(LC_ALL, "");
	std::vector<Libros> biblioteca;
	std::vector<Usuario> usuarios;

	
	biblioteca.push_back(Libros("El Quijote", "Miguel de Cervantes", "978-8408032717"));
	biblioteca.push_back(Libros("Cien anios de soledad", "Gabriel Garcia Marquez", "978-9875502475"));
	biblioteca.push_back(Libros("1984", "George Orwell", "978-8495618627"));

	int opcion = 0;
	while (true)
	{
		std::cout << "\n========== SISTEMA DE BIBLIOTECA ==========" << std::endl;
		std::cout << "1. Ver libros disponibles" << std::endl;
		std::cout << "2. Registrar usuario y pedir libro" << std::endl;
		std::cout << "3. Consultar pedido de usuario" << std::endl;
		std::cout << "4. Devolver libro" << std::endl;
		std::cout << "5. Salir" << std::endl;
		std::cout << "Seleccione una opcion: ";
		std::cin >> opcion;
		std::cin.ignore();

		if (opcion == 1)
		{
			
			std::cout << "\n=== LIBROS DISPONIBLES ===" << std::endl;
			for (int i = 0; i < biblioteca.size(); i++)
			{
				std::cout << i + 1 << ". ";
				biblioteca[i].Mostrar();
			}
		}

		else if (opcion == 2)
		{
			
			std::cout << "\n=== REGISTRAR USUARIO ===" << std::endl;
			int idUsuario;
			std::string nombreUsuario;

			std::cout << "Ingrese ID de usuario: ";
			std::cin >> idUsuario;
			std::cin.ignore();

			std::cout << "Ingrese nombre de usuario: ";
			std::getline(std::cin, nombreUsuario);

			
			bool usuarioExiste = false;
			for (Usuario& u : usuarios)
			{
				if (u.getId() == idUsuario)
				{
					usuarioExiste = true;
					if (u.getLibro() != nullptr)
					{
						std::cout << "\nEste usuario ya tiene asignado el libro: "
								  << u.getLibro()->getTitulo() << std::endl;
						break;
					}
				}
			}

			if (!usuarioExiste)
			{
				Usuario nuevoUsuario;
				nuevoUsuario.Registrar(idUsuario, nombreUsuario);
				usuarios.push_back(nuevoUsuario);
			}

			if (!usuarioExiste || usuarios.back().getLibro() == nullptr)
			{
				std::cout << "\n=== ELEGIR LIBRO ===" << std::endl;
				for (int i = 0; i < biblioteca.size(); i++)
				{
					std::cout << i + 1 << ". ";
					biblioteca[i].Mostrar();
				}

				int seleccion;
				std::cout << "Seleccione numero de libro (0 para cancelar): ";
				std::cin >> seleccion;
				std::cin.ignore();

				if (seleccion > 0 && seleccion <= biblioteca.size())
				{
					Libros& libroSeleccionado = biblioteca[seleccion - 1];

					if (!libroSeleccionado.getDisponible())
					{
						std::cout << "\nERROR: El libro '" << libroSeleccionado.getTitulo()
								  << "' NO esta disponible (ya fue pedido)." << std::endl;
					}
					else
					{
						
						for (Usuario& u : usuarios)
						{
							if (u.getId() == idUsuario)
							{
								u.AsignarLibro(&libroSeleccionado);
								libroSeleccionado.Entregar();
								std::cout << "\nExito! Se asigno '" << libroSeleccionado.getTitulo()
										  << "' al usuario " << u.getNombre() << std::endl;
								break;
							}
						}
					}
				}
				else if (seleccion != 0)
				{
					std::cout << "Opcion invalida." << std::endl;
				}
			}
		}

		else if (opcion == 3)
		{
			
			std::cout << "\n=== CONSULTAR PEDIDO DE USUARIO ===" << std::endl;
			int idConsulta;
			std::cout << "Ingrese ID de usuario: ";
			std::cin >> idConsulta;
			std::cin.ignore();

			bool encontrado = false;
			for (const Usuario& u : usuarios)
			{
				if (u.getId() == idConsulta)
				{
					encontrado = true;
					if (u.getLibro() != nullptr)
					{
						std::cout << "\nUsuario: " << u.getNombre() << std::endl;
						std::cout << "Libro pedido: " << u.getLibro()->getTitulo() << std::endl;
						std::cout << "Autor: " << u.getLibro()->getAutor() << std::endl;
						std::cout << "ISBN: " << u.getLibro()->getIsbn() << std::endl;
					}
					else
					{
						std::cout << "\nEl usuario " << u.getNombre() << " no tiene ningun libro asignado."
								  << std::endl;
					}
					break;
				}
			}

			if (!encontrado)
			{
				std::cout << "\nUsuario no encontrado en el sistema." << std::endl;
			}
		}

		else if (opcion == 4)
		{
			
			std::cout << "\n=== DEVOLVER LIBRO ===" << std::endl;
			int idDevolver;
			std::cout << "Ingrese ID de usuario: ";
			std::cin >> idDevolver;
			std::cin.ignore();

			bool encontrado = false;
			for (Usuario& u : usuarios)
			{
				if (u.getId() == idDevolver)
				{
					encontrado = true;
					if (u.getLibro() != nullptr)
					{
						std::string tituloLibro = u.getLibro()->getTitulo();
						u.getLibro()->Devolver();
						u.AsignarLibro(nullptr);
						std::cout << "\nLibro '" << tituloLibro << "' devuelto exitosamente." << std::endl;
					}
					else
					{
						std::cout << "\nEl usuario no tiene ningun libro para devolver." << std::endl;
					}
					break;
				}
			}

			if (!encontrado)
			{
				std::cout << "\nUsuario no encontrado en el sistema." << std::endl;
			}
		}

		else if (opcion == 5)
		{
			std::cout << "Saliendo del sistema. Gracias!" << std::endl;
			break;
		}

		else
		{
			std::cout << "Opcion invalida. Intente de nuevo." << std::endl;
		}
	}

	return 0;
}

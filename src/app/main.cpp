#include <cstdio>
#include <print>
#include "Application.hpp"
#include <filesystem>

int main()
{
	try
	{
		Application app(1280, 720, "scop");

		const std::filesystem::path assets = ASSET_DIR;
		// const auto knightModel = assets / "models" / "knight.obj";
		// auto& knight = app.GetScene().AddMesh(Mesh(knightModel.string()));
		// knight.material = Material((assets / "textures" / "knight.tga").string());
		// knight.dissolveNoiseTexturePath = (assets / "textures" / "solidnoise.tga").string();

		auto& figure = app.GetScene().AddMesh(Mesh::CreateUnitCube());
		figure.humanoid.emplace();
		figure.material = Material((assets / "textures" / "checkerboard.tga").string());

		app.Run();
	}
	catch (const std::exception& ex)
	{
		std::println(stderr, "{}", ex.what());
		return 1;
	}
}

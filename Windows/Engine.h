#ifndef _ENGINE_H
#define _ENGINE_H

#include <unordered_map>

#include "Utils/FileUtils.h"
#include "Utils/Internal/KlangFormat.h"
#include "Utils/Internal/Cache/TextureCache.h"

#include "Windows/Window.h"

#include "Data/PokemonData.h"
#include "Data/ItemData.h"
#include "Data/MoveData.h"
#include "Data/TrainerData.h"
#include "Data/ZoneData.h"
#include "Data/EncounterData.h"

#define PKM_NAME_FILE_ID 90
	#define PKM_FORM_NAME_FILE_ID 450
	#define PKM_NAME_COLOR_FILE_ID 483
	#define PKM_NAME_MAYUS_FILE_ID 486
	#define PKM_DESCRIPTION_FILE_ID 442
	#define PKM_TITLE_FILE_ID 464
#define MOVE_NAME_FILE_ID 403
	#define MOVE_NAME_MAYUS_FILE_ID 488
	#define MOVE_USE_FILE_ID 16
	#define MOVE_DESCRIPTION_FILE_ID 402
#define ITEM_NAME_FILE_ID 64
	#define ITEM_DESCRIPTION_FILE_ID 63
	#define ITEM_NAME_COLOR_FILE_ID 481
	#define ITEM_NAME_PLURAL_FILE_ID 482
#define LOCATION_NAME_FILE_ID 109
#define TRAINER_NAME_FILE_ID 382
	#define TRAINER_CLASS_FILE_ID 383

#define TYPE_NAME_FILE_ID 398
#define ABILITY_NAME_FILE_ID 374
#define NATURE_FILE_ID 27

#define ALL_TEXT_FILES PKM_NAME_FILE_ID, PKM_FORM_NAME_FILE_ID, PKM_NAME_COLOR_FILE_ID, PKM_NAME_MAYUS_FILE_ID, \
PKM_DESCRIPTION_FILE_ID, PKM_TITLE_FILE_ID, MOVE_NAME_FILE_ID, MOVE_NAME_MAYUS_FILE_ID, MOVE_USE_FILE_ID, \
MOVE_DESCRIPTION_FILE_ID, ITEM_NAME_FILE_ID, ITEM_DESCRIPTION_FILE_ID, ITEM_NAME_COLOR_FILE_ID, \
ITEM_NAME_PLURAL_FILE_ID, LOCATION_NAME_FILE_ID, TRAINER_NAME_FILE_ID, TRAINER_CLASS_FILE_ID, TYPE_NAME_FILE_ID, \
ABILITY_NAME_FILE_ID, NATURE_FILE_ID,

#define NARC_PATH_TEMPLATE(a, b, c) (string(a) + PATH_SEPARATOR + b + PATH_SEPARATOR + c)
#define TEXT_NARC_PATH NARC_PATH_TEMPLATE("0", "0", "2")
#define BATTLE_SPRITES_NARC_PATH NARC_PATH_TEMPLATE("0", "0", "4")
#define PKM_ICONS_NARC_PATH NARC_PATH_TEMPLATE("0", "0", "7")
#define ITEM_ICONS_NARC_PATH NARC_PATH_TEMPLATE("0", "2", "5")

class Module;

class Engine : public Window
{
public:

	Engine() = delete;
	Engine(Project* const project);
	~Engine();

	bool UnsavedData();
	void Save();

	bool PMCCheck();
	bool PatchIsInstalled();

    bool PW2BuilderCheck();
	bool PW2CodeCheck();

	void Quit(const string& msg = string());

	vector<string>* GetTextFile(u32 idx);

	u32 GetConcatDataCount(Data* data, u32 idx);
	u32 GetConcatDataIdx(Data* data, u32 idx, u32 concatIdx);

	bool StartAction(u32* selectable, u32 selected, u32 group);
	bool EndAction();

	int GetDataValue(Data* data, u32 idx, u32 field);
	u32 SetDataValue(Data* data, u32 idx, u32 field, int value);

	void InputInt(Data* data, u32 idx, u32 field, u32* selectable, u32 selected, u32 group, const string& label, int max, int min);
	void ComboBox(Data* data, u32 idx, u32 field, u32* selectable, u32 selected, u32 group, const string& label, const std::vector<std::string>* const list);
	void CheckBox(Data* data, u32 idx, u32 field, u32* selectable, u32 selected, u32 group, const string& label);
	void ListBox(Data* data, u32 idx, u32 firstField, u32* selectable, u32 selected, u32 group, const string& label, const vector<string>* const list);

    void DisplayImage(const string& narcDir, u32 imgFileIdx, u32 flags, u32 palFileIdx, u32 palIdx);
    void DisplayImage(const string& narcDir, u32 imgFileIdx, u32 flags, u32 palFileIdx, u32 palIdx, u32 x, u32 y, u32 width, u32 height);

    void DisplayPokemonIcon(u32 pokemon, u32 form, u32 sex, bool full);
    void DisplayItemIcon(u32 item, bool full);

	Project* const project;
	bool commandInput = false;

	PokemonData* pokemons;
	ItemData* items;
	MoveData* moves;
	TrainerData* trainers;
	ZoneData* zones;
	EncounterData* encounters;

protected:

	virtual ReturnState RenderGUI() override;

private:

	struct Action
	{
		Action() : selectable(nullptr), selected(0), group(0) {}
		Action(u32* selectable, u32 selected, u32 group) :
			selectable(selectable), selected(selected), group(group) {}
		Action(const Action& other) :
			selectable(other.selectable), selected(other.selected), group(other.group) {}
		const Action& operator=(const Action& other)
		{
			this->selectable = other.selectable;
			this->selected = other.selected;
			this->group = other.group;
			return *this;
		}

		u32* selectable;
		u32 selected;
		u32 group;
	};

	template<class T>
	void AddData(T*& data, const vector<string>& narcPaths)
	{
		data = new T;
		data->GenerateSections(narcPaths);
		datas.push_back(data);
	}

	bool LoadEngine();
	bool ClearEngine();

	bool SaveData();
	bool ReverseAction();
	bool ReloadData();

    void CompileBuilder();
	void LoadPatchSettings();
	void InstallPatch(string settingsPath);
	void BuildPatch();
	void UninstallPatch();

	void DownloadRepo(const string& path, const string& repo);
	void UpdateRepo(const string& path);

	void MenuBar();

	bool quit = false;
	string quitMessage = string();

	unordered_map<u32, vector<string>> textFiles;

	vector<Data*> datas = vector<Data*>();
	vector<Module*> modules = vector<Module*>();

    TextureCache textureCache;

	vector<Action> actions = vector<Action>();
	int actionIdx = -1;

	bool enableBuilder = false;
	bool patcherOptions = false;
	Klang patchSettings;
};

#define SEARCH_TEXT_SIZE 64

#define SIMPLE_REVERSE_EVENT(subType, value, newValue) engine->AddReverseEvent(moduleIdx, subType, value, newValue, false)
#define SAVE_CHECK_REVERSE_EVENT(subType, value, newValue, fileID, comparator) engine->AddReverseEvent(moduleIdx, subType, value, newValue, engine->AddSaveEvent(moduleIdx, fileID, comparator))

#define PMC_CHECK_PATH (string("vfs") + PATH_SEPARATOR + "overlay" + PATH_SEPARATOR + "overlay_0344.bin")

#define GITHUB_LINK "https://github.com/"
#define PW2CODE_LINK_PATH "Paideieitor/PW2Code"
#define PW2BUILDER_LINK_PATH "Paideieitor/PW2Builder"

#define TOOLS_DIR "Tools"
#define PATCH_DIR PathConcat(TOOLS_DIR, "PW2Code")
#define BUILDER_DIR PathConcat(TOOLS_DIR, "PW2Builder")

#define BUILDER_SOURCE "Builder.cpp"
#ifdef _WIN32
#define BUILDER_EXECUTABLE "PW2Builder.exe"
#define PAINT_EXECUTABLE "PW2Paint.exe"
#else
#define BUILDER_EXECUTABLE "./PW2Builder"
#define PAINT_EXECUTABLE "./PW2Paint"
#endif

#define PATCH_SETTINGS_FILE (string("Builder") + PATH_SEPARATOR + "buildSettings.txt")
#define PATCH_INSTALLED_FILE (string("Builder") + PATH_SEPARATOR + "install.log")

#define CONSTRUCTOR_LOAD_QUIT "Engine could not load"
#define RELOAD_CLEAR_QUIT "Failed to clear data"
#define RELOAD_LOAD_QUIT "Failed to load data"

#ifdef _WIN32
#define TEMP_CMD "temp.bat"
#else
#define TEMP_CMD "./temp.sh"
#endif

#endif // _ENGINE_H

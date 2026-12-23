<img src="./icon.png" alt="Icône" width=30% height=30%>

# Hidden and Dangerous Remaster

## What's that

H&D Remaster is a version of H&D Deluxe which is mixed with H&D Original files and others improvement made by the community and me. The aim of this version is to create a fluid game experience playable on modern OS and hardware using moderns drivers without any bugs.

### Sections

- [Installation on Linux ](https://github.com/hlfredoutrodot/hd-remaster/blob/main/install-linux.md)

- [Cheatcodes](https://github.com/hlfredoutrodot/hd-remaster/blob/main/cheatcodes.md)

## Improvement list

**binary improvements (thanks to Daemonsteufel):**

- patched enemies fast fire bug

- added save in addons

- added save in multiplayer

- removed advertising splash screen

- removed ad screen for HD2

- FFF weapons can be chose in addons

- AI can't shot friend by error

- friend AI don't change weapon without order

- friend AI don't chase enemy without order

- weapons centered in fps view

- doors can be closed again

- **newlife** and **fullhands** cheat-codes usable in multiplayer

- **nightvision** cheat-code

- wide screen correction

- added a third enemy group civil running away when there is explosion

- some game editor additional functions

- new briefing system

- a lot more mission-editing features to improve the game-engine

- inventory glitch fixed

- fix for human stuck in the ground / in crouch

- a function to prevent AI seeing through foliage

- configurable grenade explosions

**General improvement**:

- uncensored the game

- made the game standalone and launchable without admin-rights in a folder

- uncensored the game menus

- patched the multiplayer on modern windows (applied [HDDMultiplayerPatch](https://github.com/WJLiddy/HDDMultiplayerPatch))

- Original opus musics

- added gun holes

- added body gibs

- changed knife animations

- changed the game icon to the original

- Added the right 3ds max plugins files in the game directory

- removed dead body optimization in Germany6 due to the performances of new computers

- Added [DXVK](https://github.com/doitsujin/dxvk) which permit the game to be played on modern graphic cards with Vulkan

- Added [DxWrapper](https://github.com/elishacloud/dxwrapper) which permit the game to be played on DirectX 11+

- added individual allied faces from H&D Original

- reworked the setup to made the game standalone of the original game

- added a launcher/updater that verify if the HD-Remaster is properly installed and refresh it when needed

- added advanced launching functionalities like language change, auto-login and auto-host

## Download

- **Windows users:** Download the latest version in the [Release section](https://github.com/hlfredoutrodot/hd-remaster/releases)

- **Linux users:** see the - [Installation on Linux section ](https://github.com/hlfredoutrodot/hd-remaster/blob/main/install-linux.md)

## Install stand-alone

Extract-it in an user-right directory, for example C:\\users\\youruser\\, it can also be \\Documents or another. Launch the game with \\bin\\hde.exe, make a shortcut if necessary to your desktop.

## Language selection :

Theses langages are furnished with the game. Just add the argument ```language French``` to your shortcut. Simply like that : ```hde.exe language French```. If you don't do that, the game will be by default in English.

- English

- German

- French

- Spanish

- Italian

## Prepacked wrappers

As the original game is made for DirectX 8.1, wrappers are packed with the game to make it run smoothly.

**→ Don’t use** it if your PC **don’t** have **Vulkan or DirectX 11+**

### For Vulkan (+Wine)

Vulkan is a new and innovative graphical API that offer much more performances and optimizations for the graphics. It wrappers can be used on Windows, to make the game use it, or it can be used on Linux, under a wine/proton instance, to make sure that the game run properly and smoothly.

→ Just copy the files in the \\bin\\wrap\_Vulkan\\ to \\bin

### For DirectX

For PCs that run with DirectX 11,using the DxWrapper can be a solution to make the game smoother, in particular on Intel Drivers.

→ Just copy the files in the \\bin\\wrap\_DirectX\\ to \\bin

## Update

Just verify your current version in the file "version.txt". If there is a newer, download it in the release section of this repository. Extract it in the folder of the instance you want to update and replace files.

## Note

Please consider that version was made for 64-bits computer, some files, including the wrappers or the game.exe can only run on 64-bits.

# For the modders

## 3DS Max 5.0 Retired version for free

- 5.0 run on 64 bits Windows (XP/7/8/10/11)

You can have this version [here](https://mega.nz/file/oDMg1TYY#dzxXwq7gDOJtkdwIoA5CUibJY3qFBqoOiyD0ckIrnbg), please, follow the instructions in the README.txt file.

→ if at launch 3DS Max give you an error of license, don’t panic ! Go to the license selector of 3DS Max (can be found in the start menu) and select network license again.

## 3DS Max i3d plugins

If you seek for the original i3d plugins written by the developers, I give the 3DS Max 3.0 and the 3DS Max 5.0 versions in the file of HD-Remaster in the \\editor\\plugins folder

Please, do not forget to add the DLL present in the \\editor\\plugins\\DLL folder next to the 3DS Max .exe

## The workaround behind the standalone launch

### Explanations

By default the game keeps his settings in the windows registry. It also seek for the Installation Path and if it's not present, it block the launch of the game. The keys where the settings are stored are in the user section of the registry but the InstallPath key is admin-righted. 

Since that, I added the ```\bin\\regadd.reg``` to add manually the key when you're admin.
Fortunately, you no more need this manual add, since the urlmon.dll wrap the registry calls and redirect the ```InstallPath``` key to a fake key.

It permit the game to launch without any admin-rights on all systems that you want. (The wine users on linux just have to had a dll redirection ```urlmon = n,b``` in lutris for example.)

Only the keys necessary to the settings of the game (keys, etc) are stored in the registry, so synced with the other instances of H&D, installed or standalone.

### Honest part
The urlmon.dll was made with AI (Gemini) since I have no competencies in C++ programmation and Registry wrapping are hard to made. It was the simplest system to wrap the registry (dxwnd was to complicate and to heavy to just wrap one registry). This little dll doesn't represent any danger or problem, you can also delete it and use the regadd.reg methode instead. I compiled it myself under Linux and it source code is in the ```/bin``` folder of the repository.

# Credits

[Michal Bačík](https://github.com/mice777), original developer of the game engine

NilsZ/Daemonsteufel for [his improvement](https://www.moddb.com/mods/hidden-and-dangerous-extended/downloads/binary-patch-052023-coop-saving) of the game engine

[HDDMultiplayerPatch](https://github.com/WJLiddy/HDDMultiplayerPatch)

[DXVK](https://github.com/doitsujin/dxvk)

[DxWrapper](https://github.com/elishacloud/dxwrapper)


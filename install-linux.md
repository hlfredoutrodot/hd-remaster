# Install Hidden and Dangerous Remaster on Linux

## 1. Installing Lutris

### Fedora

`sudo dnf install lutris`

### Flatpak

Some problems with icons and shortcut are remaining, if you can, don't use flatpak.

`flatpak install flathub net.lutris.Lutris`

### Other distributions

 Just search for the package that fit your distribution and you're done.
 
## 2. Adding the game in Lutris

Download the .yaml installation script [here](https://raw.githubusercontent.com/hlfredoutrodot/hd-remaster/main/lutris_hd-remaster.yaml). Go in Lutris, click + to add a game, select `execute an installation yaml script` and follow the steps.

Once finished, the game is ready! Click on it and launch it. Select your graphical options and you're done. 

### Troubleshooting

If you have some problems with the game, in fullscreen for example, click on your game in lutris, deploy the drop-up menu in the bottom of the interface, and select `execute winecfg`. In it, search for graphical options, an create a virtual desktop with your resolution and disable window decoration.
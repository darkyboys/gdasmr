# An Open Source Program For Creators Wanting To Record ASMR On Linux With Mouse And Keyboard
No need to setup complex microphone setup and sweat! Just use these "Goblin's Demonic ASMR Recorders"!

The "Goblin's Demonic ASMR Recorders" currently is consists of 2 programs:
 - mouse : used to simulate mouse sound
 - kb : used to simulate keyboard sound
 
mouse muse be run as root as it uses `uinput` to detect clicks and you must run it as `sudo -E mouse` and then give it the `/dev/input/eventX` pointing to your actual mouse! In case you don't know it then use `evtest`.

kb is simple just run kb and it will run.

 > Note: *You must have click.mp3 and thock.wav files in your current directory from which mouse and kb are launched! In case you don't know then use the default sounds came with the program*
 
The musics under `assets` directory are from pixabay and modified to use, Although thanks to pixabay team for hosting this awesome music library.

## The project is licensed under the MIT License!
Feel free to do anything you want.

## Building
building is simple you must have the `cook` build system which you can find at [https://github.com/darkyboys/cook](cook).

once installed the cook build system , Make sure that you are on X11 , The mouse can work without X11 but kb can't! 

once everything is done just clone this repository and run cook inside the clone! You will get the ready to use binaries inside the `bin` directory.

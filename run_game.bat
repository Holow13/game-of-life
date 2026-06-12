@echo off
start "Game of Life" wt.exe -w 0 wsl.exe -e bash -lc "cd '/mnt/d/ghjtrn/D12P02_ID_1577490-Team_TL_odessaal_adeb8b52_677c_43f2-1-master' && ./game_of_life < src/glider.txt"

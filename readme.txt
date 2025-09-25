Askisi 2 - Perigrafi ergasias

Onoma:
Michail - Angelos Zafeiropoulos
1115 2019 00274

Perigrafi:
H askisi ikanopoiei tis apaitiseis tis ekfwnisis kai apoteleitai apo 3 ektelesima arxeia.
Gia tin askisi auti exoun ginei oi parakatw paradoxes:
1. Xrisimopoiw 2 conditional variables (empty kai full buffer) kai 2 mutex (gia to buffer kai gia to print sto logfile).
2. Oi epikoinwnies twn diergasiwn kai twn threads ginetai me sockets. 
3. Gia to buffer, kathe stoixeio tou periexei oles tis aparaitites plirofories, opws source/target directory, source/target
host, source/target port kai filename.
4. To Makefile kanei separate compilation, opws ziteitai.

Odigies ektelesis:
Gia tin ektelesi tou programmatos prepei o xristis prwta na ftiaksei tous fakelous source kai target, vazontas stous source
kapoia endeiktika arxeia, enw oi fakeloi target prepei na einai entelws adeioi.

Episis, to config.txt (me opoio onoma epithumei o xristis) prepei episis na uparxei kai na periexei dipletes (source target),
opws perigrafetai stin ekfwnisi tis askisis.

Ta orismata ektelesis einai akrivws opws tis ekfwnisis kai fainontai kai stis parakatw endeiktikes ekteleseis.

Ekteleseis askisis:

linux08:/home/users/sdi1900274/syspro/project2>ls -l source?
source1:
total 40
-rw-r--r-- 1 sdi1900274 undergr 4913 May 21 18:06 fileA.txt
-rw-r--r-- 1 sdi1900274 undergr 4913 May 21 18:07 fileB.txt
-rw-r--r-- 1 sdi1900274 undergr 4913 May 21 18:07 fileC.txt
-rw-r--r-- 1 sdi1900274 undergr 4913 May 21 18:07 fileD.txt
-rw-r--r-- 1 sdi1900274 undergr 4913 May 21 18:07 fileE.txt

source2:
total 40
-rw-r--r-- 1 sdi1900274 undergr 4913 May 21 18:07 fileA.txt
-rw-r--r-- 1 sdi1900274 undergr 4913 May 21 18:07 fileB.txt
-rw-r--r-- 1 sdi1900274 undergr 4913 May 21 18:07 fileC.txt
-rw-r--r-- 1 sdi1900274 undergr 4913 May 21 18:07 fileD.txt
-rw-r--r-- 1 sdi1900274 undergr 4913 May 21 18:07 fileE.txt

source3:
total 40
-rw-r--r-- 1 sdi1900274 undergr 4913 May 21 18:07 fileA.txt
-rw-r--r-- 1 sdi1900274 undergr 4913 May 21 18:07 fileB.txt
-rw-r--r-- 1 sdi1900274 undergr 4913 May 21 18:07 fileC.txt
-rw-r--r-- 1 sdi1900274 undergr 4913 May 21 18:07 fileD.txt
-rw-r--r-- 1 sdi1900274 undergr 4913 May 21 18:07 fileE.txt
linux08:/home/users/sdi1900274/syspro/project2>ls -l target?
target1:
total 0

target2:
total 0

target3:
total 0
linux08:/home/users/sdi1900274/syspro/project2>

linux08:/home/users/sdi1900274/syspro/project2>cat config.txt
/source1@linux08:5001 /target1@linux09:5001
/source2@linux08:5001 /target2@linux09:5001

linux08:/home/users/sdi1900274/syspro/project2>./nfs_client -p 5001

linux09:/home/users/sdi1900274/syspro/project2>./nfs_client -p 5001

linux10:/home/users/sdi1900274/syspro/project2>./nfs_manager
Usage: ./nfs_manager -l <manager_logfile> -c <config_file> -n <worker_limit> -p <port_number> -b <buffer_size>
linux10:/home/users/sdi1900274/syspro/project2>./nfs_manager -l manager_log.log -c config.txt -n 5 -p 8765 -b 12
 >> Found Buffer Empty
 >> Found Buffer Empty
 >> Found Buffer Empty
 >> Found Buffer Empty
 >> Found Buffer Empty
[2025-05-21 18:12:43] Added file: /source1/fileC.txt@linux08:5001 -> /target1/fileC.txt@linux09:5001
Thread obtained: fileC.txt
[2025-05-21 18:12:43] Added file: /source1/fileE.txt@linux08:5001 -> /target1/fileE.txt@linux09:5001
[2025-05-21 18:12:43] Added file: /source1/fileA.txt@linux08:5001 -> /target1/fileA.txt@linux09:5001
[2025-05-21 18:12:43] Added file: /source1/fileB.txt@linux08:5001 -> /target1/fileB.txt@linux09:5001
Thread obtained: fileE.txt
[2025-05-21 18:12:43] Added file: /source1/fileD.txt@linux08:5001 -> /target1/fileD.txt@linux09:5001
Thread obtained: fileA.txt
Thread obtained: fileB.txt
Thread obtained: fileD.txt
[2025-05-21 18:12:43] [/source1/fileC.txt@linux08:5001] [/target1/fileC.txt@linux09:5001] [140316147918592] [PULL] [SUCCESS] [4913 bytes pulled]
[2025-05-21 18:12:43] [/source1/fileC.txt@linux08:5001] [/target1/fileC.txt@linux09:5001] [140316147918592] [PUSH] [SUCCESS] [4913 bytes pushed]
 >> Found Buffer Empty
[2025-05-21 18:12:43] [/source1/fileB.txt@linux08:5001] [/target1/fileB.txt@linux09:5001] [140316131133184] [PULL] [SUCCESS] [4913 bytes pulled]
[2025-05-21 18:12:43] [/source1/fileB.txt@linux08:5001] [/target1/fileB.txt@linux09:5001] [140316131133184] [PUSH] [SUCCESS] [4913 bytes pushed]
 >> Found Buffer Empty
[2025-05-21 18:12:43] [/source1/fileE.txt@linux08:5001] [/target1/fileE.txt@linux09:5001] [140316122740480] [PULL] [SUCCESS] [4913 bytes pulled]
[2025-05-21 18:12:43] [/source1/fileE.txt@linux08:5001] [/target1/fileE.txt@linux09:5001] [140316122740480] [PUSH] [SUCCESS] [4913 bytes pushed]
 >> Found Buffer Empty
[2025-05-21 18:12:43] Added file: /source2/fileC.txt@linux08:5001 -> /target2/fileC.txt@linux09:5001
Thread obtained: fileC.txt
Thread obtained: fileE.txt
[2025-05-21 18:12:43] Added file: /source2/fileE.txt@linux08:5001 -> /target2/fileE.txt@linux09:5001
[2025-05-21 18:12:43] Added file: /source2/fileA.txt@linux08:5001 -> /target2/fileA.txt@linux09:5001
[2025-05-21 18:12:43] Added file: /source2/fileB.txt@linux08:5001 -> /target2/fileB.txt@linux09:5001
[2025-05-21 18:12:43] Added file: /source2/fileD.txt@linux08:5001 -> /target2/fileD.txt@linux09:5001
Thread obtained: [2025-05-21 18:12:43] [/source1/fileA.txt@linux08:5001] [/target1/fileA.txt@linux09:5001] [140316139525888] [PULL] [SUCCESS] [4913 bytes pulled]fileA.txt

[2025-05-21 18:12:43] [/source1/fileA.txt@linux08:5001] [/target1/fileA.txt@linux09:5001] [140316139525888] [PUSH] [SUCCESS] [4913 bytes pushed]
Thread obtained: fileB.txt
[2025-05-21 18:12:43] [/source1/fileD.txt@linux08:5001] [/target1/fileD.txt@linux09:5001] [140316044687104] [PULL] [SUCCESS] [4913 bytes pulled]
[2025-05-21 18:12:43] [/source1/fileD.txt@linux08:5001] [/target1/fileD.txt@linux09:5001] [140316044687104] [PUSH] [SUCCESS] [4913 bytes pushed]
Thread obtained: fileD.txt
[2025-05-21 18:12:43] [/source2/fileC.txt@linux08:5001] [/target2/fileC.txt@linux09:5001] [140316147918592] [PULL] [SUCCESS] [4913 bytes pulled]
[2025-05-21 18:12:43] [/source2/fileC.txt@linux08:5001] [/target2/fileC.txt@linux09:5001] [140316147918592] [PUSH] [SUCCESS] [4913 bytes pushed]
 >> Found Buffer Empty
[2025-05-21 18:12:43] [/source2/fileE.txt@linux08:5001] [/target2/fileE.txt@linux09:5001] [140316131133184] [PULL] [SUCCESS] [4913 bytes pulled]
[2025-05-21 18:12:43] [/source2/fileE.txt@linux08:5001] [/target2/fileE.txt@linux09:5001] [140316131133184] [PUSH] [SUCCESS] [4913 bytes pushed]
 >> Found Buffer Empty
[2025-05-21 18:12:43] [/source2/fileB.txt@linux08:5001] [/target2/fileB.txt@linux09:5001] [140316139525888] [PULL] [SUCCESS] [4913 bytes pulled]
[2025-05-21 18:12:43] [/source2/fileB.txt@linux08:5001] [/target2/fileB.txt@linux09:5001] [140316139525888] [PUSH] [SUCCESS] [4913 bytes pushed]
 >> Found Buffer Empty
[2025-05-21 18:12:43] [/source2/fileA.txt@linux08:5001] [/target2/fileA.txt@linux09:5001] [140316122740480] [PULL] [SUCCESS] [4913 bytes pulled]
[2025-05-21 18:12:43] [/source2/fileA.txt@linux08:5001] [/target2/fileA.txt@linux09:5001] [140316122740480] [PUSH] [SUCCESS] [4913 bytes pushed]
 >> Found Buffer Empty
[2025-05-21 18:12:43] [/source2/fileD.txt@linux08:5001] [/target2/fileD.txt@linux09:5001] [140316044687104] [PULL] [SUCCESS] [4913 bytes pulled]
[2025-05-21 18:12:43] [/source2/fileD.txt@linux08:5001] [/target2/fileD.txt@linux09:5001] [140316044687104] [PUSH] [SUCCESS] [4913 bytes pushed]
 >> Found Buffer Empty
[2025-05-21 18:16:20] Added file: /source3/fileC.txt@linux08:5001 -> /target3/fileC.txt@linux09:5001
Thread obtained: fileC.txt
[2025-05-21 18:16:20] Added file: /source3/fileE.txt@linux08:5001 -> /target3/fileE.txt@linux09:5001
Thread obtained: fileE.txt
[2025-05-21 18:16:20] Added file: /source3/fileA.txt@linux08:5001 -> /target3/fileA.txt@linux09:5001
[2025-05-21 18:16:20] Added file: /source3/fileB.txt@linux08:5001 -> /target3/fileB.txt@linux09:5001
Thread obtained: fileB.txt
[2025-05-21 18:16:20] Added file: /source3/fileD.txt@linux08:5001 -> /target3/fileD.txt@linux09:5001
Thread obtained: fileD.txt
Thread obtained: fileA.txt
[2025-05-21 18:16:20] [/source3/fileE.txt@linux08:5001] [/target3/fileE.txt@linux09:5001] [140316131133184] [PULL] [SUCCESS] [4913 bytes pulled]
[2025-05-21 18:16:20] [/source3/fileE.txt@linux08:5001] [/target3/fileE.txt@linux09:5001] [140316131133184] [PUSH] [SUCCESS] [4913 bytes pushed]
 >> Found Buffer Empty
[2025-05-21 18:16:20] [/source3/fileC.txt@linux08:5001] [/target3/fileC.txt@linux09:5001] [140316147918592] [PULL] [SUCCESS] [4913 bytes pulled]
[2025-05-21 18:16:20] [/source3/fileC.txt@linux08:5001] [/target3/fileC.txt@linux09:5001] [140316147918592] [PUSH] [SUCCESS] [4913 bytes pushed]
 >> Found Buffer Empty
[2025-05-21 18:16:20] [/source3/fileA.txt@linux08:5001] [/target3/fileA.txt@linux09:5001] [140316122740480] [PULL] [SUCCESS] [4913 bytes pulled]
[2025-05-21 18:16:20] [/source3/fileA.txt@linux08:5001] [/target3/fileA.txt@linux09:5001] [140316122740480] [PUSH] [SUCCESS] [4913 bytes pushed]
 >> Found Buffer Empty
[2025-05-21 18:16:20] [/source3/fileB.txt@linux08:5001] [/target3/fileB.txt@linux09:5001] [140316139525888] [PULL] [SUCCESS] [4913 bytes pulled]
[2025-05-21 18:16:20] [/source3/fileB.txt@linux08:5001] [/target3/fileB.txt@linux09:5001] [140316139525888] [PUSH] [SUCCESS] [4913 bytes pushed]
 >> Found Buffer Empty
[2025-05-21 18:16:20] [/source3/fileD.txt@linux08:5001] [/target3/fileD.txt@linux09:5001] [140316044687104] [PULL] [SUCCESS] [4913 bytes pulled]
[2025-05-21 18:16:20] [/source3/fileD.txt@linux08:5001] [/target3/fileD.txt@linux09:5001] [140316044687104] [PUSH] [SUCCESS] [4913 bytes pushed]
 >> Found Buffer Empty
[2025-05-21 18:17:02] Shutting down manager...
[2025-05-21 18:17:02] Waiting for all active workers to finish.
Thread will exit
Thread will exit
Thread will exit
Thread will exit
Thread will exit
[2025-05-21 18:17:02] Processing remaining queued tasks.
[2025-05-21 18:17:02] Manager shutdown complete.
linux10:/home/users/sdi1900274/syspro/project2>

linux11:/home/users/sdi1900274/syspro/project2>./nfs_console -l console_log.log -h linux10 -p 8765
> add /source3@linux08:5001 /target3@linux09:5001
[2025-05-21 18:16:20] Added file: /source3/fileC.txt@linux08:5001 -> /target3/fileC.txt@linux09:5001
[2025-05-21 18:16:20] Added file: /source3/fileE.txt@linux08:5001 -> /target3/fileE.txt@linux09:5001
[2025-05-21 18:16:20] Added file: /source3/fileA.txt@linux08:5001 -> /target3/fileA.txt@linux09:5001
[2025-05-21 18:16:20] Added file: /source3/fileB.txt@linux08:5001 -> /target3/fileB.txt@linux09:5001
[2025-05-21 18:16:20] Added file: /source3/fileD.txt@linux08:5001 -> /target3/fileD.txt@linux09:5001
> cancel source5
[2025-05-21 18:16:49] Directory not synchronized: source5
> shutdown
[2025-05-21 18:17:02] Shutting down manager...
[2025-05-21 18:17:02] Waiting for all active workers to finish.
[2025-05-21 18:17:02] Processing remaining queued tasks.
[2025-05-21 18:17:02] Manager shutdown complete.
linux11:/home/users/sdi1900274/syspro/project2>
// Copie ce fichier en « secrets.h » dans le même dossier que main.cpp (src/), puis remplis-le.
// NE JAMAIS partager secrets.h (ni le mettre sur GitHub) : il contient la clé du groupe.
// Ajoute la ligne « src/secrets.h » dans .gitignore.

// Wi-Fi du partage de connexion du téléphone (2,4 GHz ; sur iPhone : « Maximiser la compatibilité »)
#define WIFI_STA_SSID "NOM_DU_PARTAGE"
#define WIFI_STA_MDP  "MOT_DE_PASSE"

// Serveur Icebox (à demander aux profs / Moodle)
#define ICEBOX_HOST  "bi.dev.icam.school"     // nom du serveur, sans https://
#define ICEBOX_PORT  443
#define ICEBOX_HTTPS 1                        // 1 = HTTPS (port 443), 0 = HTTP (port 80)

// Chemin complet de la requête GET, avec %d à la place du nombre de minutes restantes.
// D'après le site bi.dev.icam.school (page « View Experience » : idexperience, prediction en minutes),
// le chemin ressemble probablement à :
//   "/icebox/createPrediction.php?idexperience=123&secretkey=XXXX&remainingTime=%d"
// MAIS les noms exacts des paramètres (idexperience, secretkey, remainingTime : ce dernier confirmé par le serveur) ne sont écrits dans aucun document du cours :
// à confirmer avec les profs / l'expert IoT avant l'essai officiel. Le serveur répond avec un message qui s'affiche sur la page.
// Si le chemin contient un « % » (ex. %20), écris-le « %% ».
#define ICEBOX_CHEMIN "/icebox/createPrediction.php?idexperience=123&secretkey=XXXX&remainingTime=%d"

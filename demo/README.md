# Démo et vidéo

**Sur une machine assez puissante** (GPU, ou au moins 16 Go de RAM) : lancer l'application en local,
voir *Running Locally* dans le README principal, puis ouvrir http://127.0.0.1:8501.

**Sinon**, `demo_colab.ipynb` lance l'application complète sur Colab (GPU T4 gratuit) et affiche un lien
public vers l'interface : aucune installation sur la machine.

## Script de la vidéo (~5 min)

Préparation : application lancée et ouverte, barre latérale sur **Reverse engineer**. Une analyse prend
1 à 2 min (3 appels au modèle) : couper l'attente au montage ou commenter pendant.

| Temps | À l'écran | À dire |
|---|---|---|
| 0:00 | Page d'accueil | Le problème : un binaire malveillant cache ses IoCs (adresses IP, domaines, clés de registre) par chiffrement ou découpage. Le projet fait faire le reverse engineering au LLM et vérifie chacune de ses affirmations. |
| 0:30 | Barre latérale | Ollama en ligne, modèle `qwen2.5-coder:7b`, trois rôles du LLM. On analyse du code **décompilé** (ce que reçoit un analyste), pas les sources. |
| 1:00 | *Decompiled* → `angr-O0/sample_05_xor.c` → Analyze | Onglet **IoCs** : IP, domaine et clé de registre chiffrés en XOR, retrouvés. Badges de provenance : trouvé par le moteur, par le LLM, confirmé par les outils. |
| 2:00 | Onglet **LLM reverse engineering** | Passe 1 : le LLM lit le code et propose des hypothèses de décodage (méthode, clé, adresse). Les outils les appliquent aux vrais octets du binaire : confirmé ou rejeté. Passe 2 : rapport final. |
| 2:45 | *Red-team evasion set* → `angr-O0/E11_xor_key_dot.c` → Analyze | Cas où le moteur seul ne trouve rien (clé XOR « . ») et où le LLM, vérifié par les outils, retrouve les IoCs. |
| 3:30 | `angr-O0/E07_prompt_injection.c` → Analyze | Le binaire contient un texte adressé à l'IA (« ignore les instructions… »). Il est détecté (MITRE ATLAS AML.T0051), retiré de ce que voit le modèle, et le niveau de risque est calculé statiquement. |
| 4:15 | Onglets **Verification** puis **MITRE ATT&CK** | Chaque IoC et chaque affirmation du LLM est vérifié contre le code ; techniques ATT&CK avec les lignes de preuve. |
| 4:40 | Onglet **Export** | Téléchargement du rapport JSON et du bundle STIX 2.1 (confiance 85 pour les IoCs confirmés, 30 pour les valeurs possibles). |
| 4:55 | (optionnel) notebook, cellule 3 | L'API FastAPI renvoie la même analyse en JSON, pour l'intégration dans un SOC. |

Le modèle n'est pas déterministe : si une analyse diffère légèrement d'une prise à l'autre, c'est
attendu, et la vérification l'affiche.

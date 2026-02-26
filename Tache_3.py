"""This Python program requests a list of 466550 words from a website, multiplies it 10 times 
(to have more data to process and a better performance comparison), 
and sorts it in descending order. The program displays the first 1000 sorted words."""

import time
import requests

mots = []

# Request words from the website
url = "https://raw.githubusercontent.com/dwyl/english-words/refs/heads/master/words.txt"
reponse = requests.get(url)
debut = time.perf_counter()  # Start performance measurement.
if reponse.status_code == 200:
    donnees = reponse.text.strip()
    mots = [x for x in donnees.split()]
else:
    print("Erreur", reponse.status_code)

# Copy the list 10 times to have more data to process.
mots = mots * 10

# Sort in descending order and display the first 1000 words.
mots.sort(reverse=True)
print(mots[0:1000])
print(f"La liste précédente contient les 1000 premiers mots triés en ordre décroissant sur un total de {len(mots)} words.")

# End performance measurement and display the result.
fin = time.perf_counter()
print(f"Temps de traitement : {fin - debut:.6f} seconds")
import random
import string

def generer_mot_aleatoire(longueur_min=3, longueur_max=10):
    """Génère un mot aléatoire"""
    longueur = random.randint(longueur_min, longueur_max)
    return ''.join(random.choices(string.ascii_lowercase, k=longueur))

def generer_fichier_mots(nom_fichier, nb_caracteres_cible=1000000):
    """
    Génère un fichier texte contenant environ 1 million de caractères
    composé uniquement de mots séparés par des espaces ou retours à la ligne
    """
    total_caracteres = 0
    compteur_mots = 0
    
    with open(nom_fichier, 'w', encoding='utf-8') as f:
        while total_caracteres < nb_caracteres_cible:
            mot = generer_mot_aleatoire()
            
            # Ajouter un espace ou retour à la ligne aléatoirement
            separateur = '\n' if compteur_mots % 10 == 0 else ' '
            
            ligne = mot + separateur
            f.write(ligne)
            
            total_caracteres += len(ligne)
            compteur_mots += 1
    
    print(f"✓ Fichier '{nom_fichier}' créé avec succès!")
    print(f"✓ Nombre total de caractères : {total_caracteres:,}")
    print(f"✓ Nombre de mots générés : {compteur_mots:,}")

# Exécution
if __name__ == "__main__":
    generer_fichier_mots("test1.txt", 1000000)
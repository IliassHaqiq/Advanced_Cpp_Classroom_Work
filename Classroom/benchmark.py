import subprocess
import time
import os
import matplotlib.pyplot as plt
import numpy as np

def compile_cpp(source_file, output_exe):
    """Compile un fichier C++"""
    print(f"Compilation de {source_file}...")
    cmd = ['g++', '-std=c++11', '-O2', source_file, '-o', output_exe]
    result = subprocess.run(cmd, capture_output=True, text=True)
    
    if result.returncode != 0:
        print(f"✗ Erreur de compilation:\n{result.stderr}")
        return False
    print(f"✓ {output_exe} compilé avec succès")
    return True

def run_benchmark(exe_name, timeout=60):
    """Exécute le programme et mesure le temps"""
    print(f"Exécution de {exe_name}...")
    
    start_time = time.time()
    try:
        result = subprocess.run([f'./{exe_name}'], 
                              input="skip\n", 
                              capture_output=True, 
                              text=True,
                              timeout=timeout)
        end_time = time.time()
        
        execution_time = (end_time - start_time) * 1000
        
        if result.returncode != 0:
            print(f"✗ Erreur d'exécution:\n{result.stderr}")
            return None, None
        
        print(f"✓ Temps: {execution_time:.2f} ms")
        return execution_time, result.stdout
        
    except subprocess.TimeoutExpired:
        print(f"✗ Timeout après {timeout}s - taille trop grande")
        return None, None

def extract_metrics(output):
    """Extrait les métriques de performance"""
    lines = output.split('\n')
    metrics = {}
    
    for line in lines:
        if "noeuds" in line.lower():
            try:
                metrics['nodes'] = int(line.split(':')[1].strip().split()[0])
            except:
                pass
        if "hauteur" in line.lower():
            try:
                metrics['height'] = int(line.split(':')[1].strip())
            except:
                pass
        if "microsecondes" in line.lower():
            try:
                metrics['traversal_us'] = float(line.split(':')[1].strip().split()[0])
            except:
                pass
    
    return metrics

def generate_input_file(num_words, filename="input.txt"):
    """Génère un fichier avec des mots"""
    with open(filename, 'w') as f:
        for i in range(num_words):
            f.write(f"word{i:010d} ")

def plot_comparison(results):
    """Génère des graphiques de comparaison"""
    # Récupérer toutes les tailles testées
    all_sizes = sorted(set(r['size'] for r in results['FileTree.cpp'] + results['FileTreeBinaire.cpp']))
    
    # Extraire les données pour chaque type d'arbre
    ft_data = {r['size']: r for r in results['FileTree.cpp']}
    bst_data = {r['size']: r for r in results['FileTreeBinaire.cpp']}
    
    # Préparer les données pour le graphique (seulement les tailles avec les deux résultats)
    common_sizes = [s for s in all_sizes if s in ft_data and s in bst_data]
    
    if len(common_sizes) < 2:
        print("⚠ Pas assez de données communes pour générer les graphiques")
        print("\nRésultats disponibles:")
        print(f"FileTree: {list(ft_data.keys())}")
        print(f"BST: {list(bst_data.keys())}")
        return
    
    ft_times = [ft_data[s]['total_time'] for s in common_sizes]
    bst_times = [bst_data[s]['total_time'] for s in common_sizes]
    ft_heights = [ft_data[s]['height'] for s in common_sizes]
    bst_heights = [bst_data[s]['height'] for s in common_sizes]
    ft_traversal = [ft_data[s]['traversal_us'] for s in common_sizes]
    bst_traversal = [bst_data[s]['traversal_us'] for s in common_sizes]
    
    # Créer une figure avec 3 subplots
    fig, axes = plt.subplots(1, 3, figsize=(18, 5))
    fig.suptitle('Comparaison des Arbres Binaires', fontsize=16, fontweight='bold')
    
    # Graphique 1: Temps total
    axes[0].plot(common_sizes, ft_times, 'o-', label='FileTree (Complet)', linewidth=2, markersize=8)
    axes[0].plot(common_sizes, bst_times, 's-', label='BST (Recherche)', linewidth=2, markersize=8)
    axes[0].set_xlabel('Nombre de mots', fontsize=12)
    axes[0].set_ylabel('Temps total (ms)', fontsize=12)
    axes[0].set_title('Temps de chargement + parcours', fontsize=13)
    axes[0].legend()
    axes[0].grid(True, alpha=0.3)
    if max(common_sizes) / min(common_sizes) > 100:
        axes[0].set_xscale('log')
    
    # Graphique 2: Hauteur de l'arbre
    axes[1].plot(common_sizes, ft_heights, 'o-', label='FileTree (Complet)', linewidth=2, markersize=8)
    axes[1].plot(common_sizes, bst_heights, 's-', label='BST (Recherche)', linewidth=2, markersize=8)
    axes[1].set_xlabel('Nombre de mots', fontsize=12)
    axes[1].set_ylabel('Hauteur', fontsize=12)
    axes[1].set_title('Hauteur de l\'arbre', fontsize=13)
    axes[1].legend()
    axes[1].grid(True, alpha=0.3)
    if max(common_sizes) / min(common_sizes) > 100:
        axes[1].set_xscale('log')
    
    # Graphique 3: Temps de parcours
    axes[2].plot(common_sizes, ft_traversal, 'o-', label='FileTree (BFS)', linewidth=2, markersize=8)
    axes[2].plot(common_sizes, bst_traversal, 's-', label='BST (Infixe)', linewidth=2, markersize=8)
    axes[2].set_xlabel('Nombre de mots', fontsize=12)
    axes[2].set_ylabel('Temps de parcours (μs)', fontsize=12)
    axes[2].set_title('Temps de parcours', fontsize=13)
    axes[2].legend()
    axes[2].grid(True, alpha=0.3)
    if max(common_sizes) / min(common_sizes) > 100:
        axes[2].set_xscale('log')
    
    plt.tight_layout()
    plt.savefig('benchmark_comparison.png', dpi=300, bbox_inches='tight')
    print(f"\n✓ Graphique sauvegardé: benchmark_comparison.png (avec {len(common_sizes)} points)")
    plt.show()

def main():
    # Tailles progressives avec timeout
    test_sizes = [1000, 10000, 100000]
    
    files = {
        'FileTree.cpp': 'filetree.exe',
        'FileTreeBinaire.cpp': 'filetreebinaire.exe'
    }
    
    print("="*70)
    print("BENCHMARK DES ARBRES BINAIRES")
    print("="*70 + "\n")
    
    # Compilation
    for source, exe in files.items():
        if not compile_cpp(source, exe):
            print(f"Abandon du benchmark pour {source}")
            return
    
    print("\n" + "="*70)
    print("EXÉCUTION DES TESTS")
    print("="*70 + "\n")
    
    results = {name: [] for name in files.keys()}
    
    for size in test_sizes:
        print(f"\n--- Test avec {size} mots ---")
        generate_input_file(size)
        
        for source, exe in files.items():
            exec_time, output = run_benchmark(exe)
            
            if exec_time is not None:
                metrics = extract_metrics(output)
                results[source].append({
                    'size': size,
                    'total_time': exec_time,
                    'nodes': metrics.get('nodes', 0),
                    'height': metrics.get('height', 0),
                    'traversal_us': metrics.get('traversal_us', 0)
                })
    
    # Générer les graphiques
    print("\n" + "="*70)
    print("GÉNÉRATION DES GRAPHIQUES")
    print("="*70)
    plot_comparison(results)
    
    # Nettoyage
    print("\nNettoyage...")
    for exe in files.values():
        if os.path.exists(exe):
            os.remove(exe)
    print("✓ Benchmark terminé")

if __name__ == "__main__":
    main()

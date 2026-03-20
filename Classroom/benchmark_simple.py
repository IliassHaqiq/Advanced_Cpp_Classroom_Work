import subprocess
import time
import os

# ...existing code... (toutes les fonctions sauf plot_comparison)

def main():
    test_sizes = [1000, 10000, 100000, 1000000]
    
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
    
    # Afficher les résultats sous forme de tableau
    print("\n" + "="*70)
    print("RÉSULTATS")
    print("="*70 + "\n")
    
    print(f"{'Taille':<15} {'Type':<20} {'Temps(ms)':<15} {'Hauteur':<10} {'Parcours(μs)':<15}")
    print("-"*75)
    
    for size in test_sizes:
        for source in files.keys():
            r = next((x for x in results[source] if x['size'] == size), None)
            if r:
                tree_type = "Complet" if "FileTree.cpp" in source else "BST"
                print(f"{size:<15} {tree_type:<20} {r['total_time']:<15.2f} {r['height']:<10} {r['traversal_us']:<15}")
    
    # Nettoyage
    print("\n" + "="*70)
    print("Nettoyage...")
    for exe in files.values():
        if os.path.exists(exe):
            os.remove(exe)
    print("✓ Benchmark terminé")

if __name__ == "__main__":
    main()

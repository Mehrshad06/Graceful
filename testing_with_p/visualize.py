import json
import os
import networkx as nx
import matplotlib.pyplot as plt
from typing import Dict

def draw_labeling(G: nx.Graph, labeling: Dict[str, int]):
    for node in G.nodes():
        prefix = node[0]
        G.nodes[node]['subset'] = ['A', 'B', 'C', 'D'].index(prefix)
    
    pos = nx.multipartite_layout(G, subset_key="subset")
    edge_lbl = {(u, v): abs(labeling[u] - labeling[v]) for u, v in G.edges()}
    node_lbl = {n: f"{n}\n[{labeling[n]}]" for n in G.nodes()}

    plt.figure(figsize=(13, 8))
    nx.draw(G, pos, with_labels=False, node_size=1000, node_color='#A0CBE8', edge_color='#888888', width=1.5)
    nx.draw_networkx_labels(G, pos, labels=node_lbl, font_size=8, font_weight='bold')
    nx.draw_networkx_edge_labels(G, pos, edge_labels=edge_lbl, font_color='#D95F02', font_size=8, font_weight='bold')
    
    plt.title(f"Graceful Graph Labeling - {len(G.nodes())} Nodes, {len(G.edges())} Edges", fontsize=12, fontweight='bold')
    plt.axis('off')
    # به جای plt.tight_layout() این دو خط را بگذار:
    plt.subplots_adjust(left=0.05, right=0.95, top=0.92, bottom=0.05)
    plt.show()
if __name__ == '__main__':
    json_path = os.path.join(os.path.dirname(__file__), 'labeling_result.json')
    if not os.path.exists(json_path):
        json_path = 'labeling_result.json'

    if not os.path.exists(json_path):
        print(f"[ERROR] Result file '{json_path}' not found.")
        exit(1)

    with open(json_path, 'r') as f:
        data = json.load(f)

    G = nx.Graph()
    G.add_nodes_from(data['nodes'])
    for u, v in data['edges']:
        G.add_edge(u, v)

    labeling = data['labeling']
    draw_labeling(G, labeling)
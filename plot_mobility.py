import pandas as pd
import matplotlib.pyplot as plt
import os

# Files ke naam
ue_file = 'ue_position.txt'
gnb_file = 'gnbs.txt'

print("Loading data...")

try:
    # UE data load karein
    ue_data = pd.read_csv(ue_file, on_bad_lines='skip')
    
    # Map ka setup (Aapki .cc file mein maxXAxis aur maxYAxis 4000 hain)
    plt.figure(figsize=(10, 10))
    plt.xlim(0, 4000)
    plt.ylim(0, 4000)
    
    # Har UE ka rasta plot karein (Lines aur chote dots ke sath)
    for ue_id, group in ue_data.groupby('id'):
        plt.plot(group['x'], group['y'], label=f'UE {ue_id}', linewidth=1.5, marker='.', markersize=4)
        
    # Agar gnbs.txt mojood hai toh Base Stations (Cells) ko bhi plot karein
    if os.path.exists(gnb_file):
        gnbs = pd.read_csv(gnb_file, on_bad_lines='skip')
        # Sirf unique gNBs nikalne ke liye
        unique_gnbs = gnbs.drop_duplicates(subset=['id'])
        plt.scatter(unique_gnbs['x'], unique_gnbs['y'], c='red', s=200, marker='^', edgecolors='black', label='Cell (gNB)', zorder=5)
        
        # Cell IDs likhne ke liye
        for idx, row in unique_gnbs.iterrows():
            plt.text(row['x'] + 30, row['y'] + 30, f"Cell {int(row['id'])}", fontsize=10, weight='bold')

    plt.title('UE Mobility Tracks (Fast Speed Scenario)')
    plt.xlabel('X Coordinate (meters)')
    plt.ylabel('Y Coordinate (meters)')
    plt.legend(loc='upper right', bbox_to_anchor=(1.15, 1))
    plt.grid(True, linestyle='--', alpha=0.6)
    
    # Image save karein
    output_image = 'ue_mobility_map.png'
    plt.savefig(output_image, bbox_inches='tight', dpi=300)
    print(f"[ OK ] Plot successfully saved as '{output_image}'.")
    
except Exception as e:
    print(f"Error aagaya: {e}")
    print("Make sure 'ue_position.txt' aapke current folder mein mojood hai aur simualtion thodi der chal chuki hai.")

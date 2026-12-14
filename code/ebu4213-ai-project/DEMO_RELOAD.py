# Run from the folder containing results/. Only load your own trusted files.
import json, joblib, torch
from torch import nn
from project_helpers import predict_photo
settings = json.load(open('results/settings.json'))
parts = joblib.load('results/preprocessing_knn.joblib')
network = nn.Sequential(nn.Linear(30,64), nn.ReLU(), nn.Linear(64,6))
network.load_state_dict(torch.load('results/network_state.pt', map_location='cpu', weights_only=True))
network.eval()
# Replace the filename and answers using the photo log.
answers = {'food_only':False, 'mixed_soiled':False, 'supported_single':True}
# print(predict_photo('campus_photos/your_photo.jpg', parts['scaler'], parts['pca'], network, answers, settings['threshold']))
print('Saved model loaded. Uncomment and edit the photo call to demonstrate inference.')

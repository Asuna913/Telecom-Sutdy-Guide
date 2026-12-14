"""Supplied EBU4213 helpers. Run the notebook beside the extracted data folder."""
from pathlib import Path
import random
import numpy as np
import pandas as pd
from PIL import Image
import matplotlib.pyplot as plt
from sklearn.metrics import accuracy_score, ConfusionMatrixDisplay

CLASSES = ['cardboard', 'glass', 'metal', 'paper', 'plastic', 'trash']

def image_features(path):
    with Image.open(path) as im:
        return np.asarray(im.convert('RGB').resize((32, 32)), dtype=np.float32).reshape(-1) / 255.0

def load_data(root='.'):
    root = Path(root)
    manifest = pd.read_csv(root / 'data' / 'splits.csv')
    result = {}
    for split in ['train', 'validation', 'test']:
        rows = manifest[manifest['split'] == split].reset_index(drop=True)
        X = np.stack([image_features(root / path) for path in rows.image_path])
        y = np.array([CLASSES.index(label) for label in rows.label])
        result[split] = (X, y, rows)
    return result

def show_examples(X, y):
    fig, axes = plt.subplots(2, 6, figsize=(12, 4))
    for c in range(6):
        for r, i in enumerate(np.flatnonzero(y == c)[:2]):
            axes[r, c].imshow(X[i].reshape(32, 32, 3))
            axes[r, c].set_title(CLASSES[c]); axes[r, c].axis('off')
    fig.tight_layout(); return fig

def counts_chart(y):
    counts = pd.Series([CLASSES[i] for i in y]).value_counts().reindex(CLASSES, fill_value=0)
    ax = counts.plot.bar(rot=30, ylabel='Training images', title='Training category counts')
    ax.figure.tight_layout(); print(counts); return ax.figure

def pca_plot(Z, y):
    fig, ax = plt.subplots(figsize=(7, 5))
    for i, name in enumerate(CLASSES):
        ax.scatter(Z[y == i, 0], Z[y == i, 1], s=9, alpha=.5, label=name)
    ax.set(xlabel='Principal component 1', ylabel='Principal component 2')
    ax.legend(); fig.tight_layout(); return fig

def cluster_table(clusters, y):
    return pd.crosstab(pd.Series(clusters, name='Cluster'),
                       pd.Series([CLASSES[i] for i in y], name='Image category')).reindex(columns=CLASSES, fill_value=0)

def show_errors(X, actual, predicted):
    ids = np.flatnonzero(actual != predicted)[:3]
    if not len(ids):
        print('No errors in this set.'); return None
    fig, axes = plt.subplots(1, len(ids), figsize=(4 * len(ids), 3), squeeze=False)
    for ax, i in zip(axes.ravel(), ids):
        ax.imshow(X[i].reshape(32, 32, 3)); ax.axis('off')
        ax.set_title(f'Actual: {CLASSES[actual[i]]}\nPredicted: {CLASSES[predicted[i]]}')
    fig.tight_layout(); return fig

def confusion(actual, predicted, title):
    fig, ax = plt.subplots(figsize=(7, 6))
    ConfusionMatrixDisplay.from_predictions(actual, predicted, labels=range(6),
        display_labels=CLASSES, xticks_rotation=45, ax=ax, colorbar=False)
    ax.set_title(title); fig.tight_layout(); return fig

def fit_network(Z, y, Zv, yv, lr, epochs=10, batch_size=64):
    import torch
    from torch import nn
    from torch.utils.data import TensorDataset, DataLoader
    random.seed(42); np.random.seed(42); torch.manual_seed(42)
    torch.set_num_threads(2)
    model = nn.Sequential(nn.Linear(30, 64), nn.ReLU(), nn.Linear(64, 6))
    X = torch.tensor(Z, dtype=torch.float32); Y = torch.tensor(y, dtype=torch.long)
    XV = torch.tensor(Zv, dtype=torch.float32)
    loader = DataLoader(TensorDataset(X, Y), batch_size=batch_size, shuffle=True,
                        generator=torch.Generator().manual_seed(42))
    criterion = nn.CrossEntropyLoss()
    optimizer = torch.optim.SGD(model.parameters(), lr=lr, momentum=.9)
    history = []
    for epoch in range(epochs):
        model.train(); loss_sum = 0.0
        for inputs, labels in loader:
            optimizer.zero_grad()                    # Clear old gradients
            outputs = model(inputs)                  # Forward pass
            loss = criterion(outputs, labels)        # Compare outputs with labels
            loss.backward()                          # Calculate gradients
            optimizer.step()                         # Update model parameters
            loss_sum += loss.item() * len(labels)
        model.eval()
        with torch.no_grad():
            train_acc = (model(X).argmax(1) == Y).float().mean().item() * 100
            val_pred = model(XV).argmax(1).numpy()
        row = {'epoch': epoch + 1, 'loss': loss_sum / len(Y),
               'training_accuracy': train_acc, 'validation_accuracy': accuracy_score(yv, val_pred) * 100}
        history.append(row)
        print(f"lr={lr} epoch={epoch+1} loss={row['loss']:.3f} train={train_acc:.1f}% val={row['validation_accuracy']:.1f}%")
    return model, pd.DataFrame(history)

def learning_plots(history, lr):
    fig, axes = plt.subplots(1, 2, figsize=(10, 3.5))
    axes[0].plot(history.epoch, history.loss)
    axes[0].set(xlabel='Epoch', ylabel='Mean training loss', title=f'Learning rate {lr}')
    for column in ['training_accuracy', 'validation_accuracy']:
        axes[1].plot(history.epoch, history[column], label=column)
    axes[1].set(xlabel='Epoch', ylabel='Accuracy %'); axes[1].legend()
    fig.tight_layout(); return fig

def network_scores(model, Z):
    import torch
    model.eval()
    with torch.no_grad():
        scores = torch.softmax(model(torch.tensor(Z, dtype=torch.float32)), dim=1).numpy()
    return scores.argmax(1), scores.max(1)

def review_counts(y, pred, score, threshold):
    accepted = score >= threshold
    return {'threshold': threshold, 'accepted': int(accepted.sum()),
            'referred': int((~accepted).sum()), 'wrong_accepted': int(((pred != y) & accepted).sum())}

def recommend_action(label, score, answers, threshold):
    """Simplified coursework policy. Context answers are supplied by the user."""
    needed = ['food_only', 'mixed_soiled', 'supported_single']
    if any(type(answers.get(k)) is not bool for k in needed):
        return 'Ask canteen staff', 'One or more context answers are unclear.'
    if answers['food_only']:
        return 'Food waste route', 'User identifies food only; follow the supplied decision rules and campus signage.'
    if answers['mixed_soiled']:
        return 'Separate and recheck or ask staff', 'Food or soiling can change the appropriate next step.'
    if not answers['supported_single'] or score < threshold or label not in CLASSES:
        return 'Ask canteen staff', 'Unsupported item or insufficient image score.'
    if label == 'trash':
        return 'Other waste candidate', 'Check actual canteen signage before disposal.'
    return 'Recyclable candidate', 'Clean supported material; check actual canteen signage before disposal.'

def run_policy_cases(threshold):
    clean = {'food_only': False, 'mixed_soiled': False, 'supported_single': True}
    cases = [
        ('Clean supported', 'plastic', .95, clean, 'Recyclable candidate'),
        ('Low score', 'plastic', .2, clean, 'Ask canteen staff'),
        ('Food only', 'trash', .95, dict(clean, food_only=True, supported_single=False), 'Food waste route'),
        ('Mixed or soiled', 'plastic', .95, dict(clean, mixed_soiled=True, supported_single=False), 'Separate and recheck or ask staff'),
        ('Unsupported item', 'metal', .95, dict(clean, supported_single=False), 'Ask canteen staff')]
    rows = []
    for name, label, score, answers, expected in cases:
        action, reason = recommend_action(label, score, answers, threshold)
        rows.append({'scenario': name, 'expected': expected, 'actual': action,
                     'matches': action == expected, 'reason': reason})
    return pd.DataFrame(rows)

def predict_photo(path, scaler, pca, model, answers, threshold):
    X = image_features(path)[None, :]
    Z = pca.transform(scaler.transform(X))
    pred, scores = network_scores(model, Z)
    label = CLASSES[int(pred[0])]; score = float(scores[0])
    action, reason = recommend_action(label, score, answers, threshold)
    return {'filename': str(path), 'prediction': label, 'score': score,
            'action': action, 'reason': reason}


def validate_photo_log(filename):
    """Provided checks run before inference. Blank starter rows must be completed."""
    fields = ['filename','campus','canteen_building','floor_area','capture_date','item_description','observed_category','food_only','mixed_soiled','supported_single','expected_action','score_material','comments']
    log = pd.read_csv(filename, dtype=str, encoding='utf-8-sig').fillna('')
    missing = set(fields) - set(log.columns)
    if missing:
        raise ValueError('Missing photo-log columns: ' + ', '.join(sorted(missing)))
    for col in fields:
        log[col] = log[col].str.strip()
    if len(log) != 6:
        raise ValueError('Complete exactly six photo-log rows.')
    for col in fields:
        if col not in ['observed_category','comments'] and log[col].eq('').any():
            raise ValueError('Complete ' + col + ' for every photograph.')
    if log.filename.nunique() != 6:
        raise ValueError('Use six different photograph filenames.')
    for filename in log.filename:
        if Path(filename).name != filename or not (Path('campus_photos') / filename).is_file():
            raise ValueError('Photo missing or filename invalid: ' + filename)
    flags = {}
    for col in ['food_only','mixed_soiled','supported_single','score_material']:
        if not log[col].str.lower().isin(['true','false']).all():
            raise ValueError(col + ' must contain TRUE or FALSE.')
        flags[col] = log[col].str.lower().eq('true')
    clean = flags['supported_single'] & ~flags['food_only'] & ~flags['mixed_soiled']
    food = flags['food_only'] & ~flags['mixed_soiled'] & ~flags['supported_single']
    mixed = flags['mixed_soiled'] & ~flags['food_only'] & ~flags['supported_single']
    if clean.sum()!=4 or food.sum()!=1 or mixed.sum()!=1 or not (flags['score_material']==clean).all():
        raise ValueError('Use four clean supported items, one food-only case and one mixed case, with consistent flags. Score only the four clean items.')
    if not log.loc[clean,'observed_category'].isin(CLASSES).all() or log.loc[clean,'observed_category'].nunique()<3:
        raise ValueError('The four supported items need valid observed labels across at least three categories.')
    if log.loc[~clean,'observed_category'].ne('').any():
        raise ValueError('Leave observed_category blank for food-only and mixed cases.')
    actions = ['Recyclable candidate','Other waste candidate','Food waste route','Separate and recheck or ask staff','Ask canteen staff']
    if not log.expected_action.isin(actions).all():
        raise ValueError('Use an exact expected_action label: ' + '; '.join(actions))
    return log

# EBU4213 student starter

> **Repository Note:** Raw TrashNet images (`data/images/`) are omitted to keep this Git repository lightweight. Refer to [`data/DATASET_README.md`](./data/DATASET_README.md) and [`data/TRASHNET_README.md`](./data/TRASHNET_README.md) to obtain the image dataset locally before running training cells.

Open EBU4213_Starter.ipynb in this folder. The complete supplied data/ folder is already included; no second dataset download is needed. Keep load_data('.') unchanged.

Use Python 3.12 and the supplied requirements.txt. Install with `%pip install -r requirements.txt` in your notebook, then restart the kernel. Ask a TA about installation failures. Run cells in order with Shift + Enter. Edit only marked student fields and write your answers in Markdown response cells. Settings supplied initially are starter values: confirm or change them using validation results.

Task 7: save six original photographs in campus_photos/ and complete campus_photo_log.csv before prediction. Use CSV UTF-8 and exact action labels from the worksheet. Four clean supported items must span at least three categories, with one food-only and one mixed/soiled case. The provided checks explain missing or inconsistent entries.

Task 8 uses Qwen/Qwen2.5-0.5B-Instruct downloaded from Hugging Face, running on CPU. The first model download is approximately 1 GB; allow additional memory for execution. Google access or an account is not required. Check access on your campus network. The model uses the computer cache, not the supplied dataset folder. Keep generation settings fixed for both prompts. Only edit the marked instructions sentence. If loading fails, request approved alternative evidence and record its exact prompts, outputs and source. GenAI is evaluated on illustrative cases, not automatically connected to campus predictions.

The coursework is 40% of the module. Coursework marks: written analysis 40, code/evidence 30, viva 30. Written responses in Tasks 1–9 have a combined 2,200-word limit, including the 350–400-word Task 9 reflection. Numerical result tables, captions, references, supplied instructions, code and full generation logs are excluded; substantive analytical prose counts even when placed in tables.

Save your completed notebook with actual outputs as YOUR_ID_project.ipynb. Export the same saved file with `jupyter nbconvert --to html YOUR_ID_project.ipynb` (without --execute). Open the HTML and check figures, tables and all expandable GenAI entries.

Submit one YOUR_ID_project.zip through QMplus containing notebook, HTML, project_helpers.py, requirements.txt, this README with your run notes, DEMO_RELOAD.py, results/, original campus photographs and completed log. Include results/task8_genai_outputs.json if you executed Qwen, or the approved supplied evidence if that route was used. Exclude data/, downloaded model weights, caches, worksheet and obsolete copies. No separate Word/PDF report is required. Check Submitted for grading and the announced deadline/time zone.

For your viva, use the submitted code and saved classifier. DEMO_RELOAD.py loads the saved state without retraining. Record your actual Python/package versions, selected settings, run instructions, sources and assistance. Never invent results, dates or locations.

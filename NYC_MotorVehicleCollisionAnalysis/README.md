# NYC Motor Vehicle Collision Injury Prediction

## Project overview

This project uses the New York City Motor Vehicle Collisions dataset to explore and predict whether a reported collision resulted in at least one injured person.

The unit of observation is one reported collision. The target variable is `injury_outcome`:

- `1` \= at least one person injured  
- `0` \= no persons injured

The analysis includes exploratory data analysis, a majority-class benchmark, logistic regression, and histogram-based gradient boosting. The models are selected using 2024 validation data and evaluated on a chronological 2025 test set.

## Repository contents

Place the files in this structure:

```
project/
├── Checkpoint3_FinalSubmission.ipynb
├── data/
│   └── MotorVehicleCrashes.csv
└── README.md
```

The raw CSV is not included in the submission since we set our scope to be January 1, 2021 to December 31, 2025 and we were able to apply those filters before downloading the CSV. However, in order to obtain the raw CSV go to the NYC Open Data Motor Vehicle Collisions dataset and place it at `/content/drive/MyDrive/PROJECT/data/MotorVehicleCrashes.csv`.

## Data source

NYC Open Data — Motor Vehicle Collisions (Crashes), from January 1, 2021 to December 31, 2025 is our dataset .

## Requirements

The notebook uses Python and the following packages:

- pandas  
- numpy  
- matplotlib  
- seaborn  
- scikit-learn (version 1.2 or newer)  
- jupyter (or JupyterLab)

Install them with:

```sh
python -m pip install pandas numpy matplotlib seaborn scikit-learn jupyter
```

## Setup and run

1. Clone or download the project repository.  
2. Create and activate a Python virtual environment (recommended).  
3. Install the packages listed above.  
4. Get the data: on the NYC Open Data “Motor Vehicle Collisions \- Crashes” page (dataset h9gi-nx95), filter Crash Date to 2021-01-01 through 2025-12-31 and export as CSV. Save it as ‘data/MotorVehicleCrashes.csv’. The file should have 487,657 rows and 29 columns; the notebook warns if it does not.  
5. Run from the project root. In Google Collab, mount Drive and ‘%cd’ into the project folder first, so that the same relative path works.  
6. Run the notebook from top to bottom.

Run from the project root so the notebook's relative data path resolves correctly. If the notebook currently contains an absolute path (for example, a Google Drive or personal computer path), replace it with:

```py
from pathlib import Path

DATA_PATH = Path("data") / "MotorVehicleCrashes.csv"
df_raw = pd.read_csv(DATA_PATH)
```

Do not change the study-period filtering or preprocessing without documenting the change, because it may alter the reported results.

## Analysis workflow

1. Load the collision data and construct the binary injury outcome.  
2. Review dataset structure, missingness, and descriptive patterns.  
3. Create collision-level features from vehicle, time, and location fields.  
4. Split data chronologically:  
   - Training: 2021–2023  
   - Validation: 2024  
   - Test: 2025  
5. Compare a majority-class benchmark with:  
   - Logistic regression  
   - `HistGradientBoostingClassifier` (gradient boosting)  
6. Select model settings and decision thresholds using validation data.  
7. Refit the selected model settings on 2021–2024 and evaluate once on 2025\.  
8. Report classification metrics, ROC AUC, average precision, bootstrap confidence intervals, feature interpretation, error analysis, and year-to-year stability checks.

## Reproducibility notes

- The notebook defines a random seed through `RANDOM_STATE`; keep it fixed when reproducing results.  
- Preprocessing is included in scikit-learn pipelines so transformations are fitted within the training data used for each model.  
- Model and threshold selection should use validation data only. The 2025 test set should remain reserved for final evaluation.  
- Use relative file paths rather than paths tied to an individual user's computer or cloud drive.  
- Do not commit private credentials or unnecessarily large raw data files.

## Team contributions

Complete this section before submission. Describe each member's actual contribution to the final analysis, code, and report.

- **Joanna Land** – Completed the initial data exploration, preprocessing, and analysis for Checkpoint 1 and wrote the Checkpoint 1 report. Assisted with editing and refining the Checkpoint 2 code and report. Contributed to editing and improving the Checkpoint 3 code, created the project README with setup and execution instructions, and assisted in developing and organizing the final report.  
- **Bianca Alabau** – Assisted with editing and refining the Checkpoint 1 code and report. Completed data preprocessing, feature engineering, model development, and performance evaluation for Checkpoint 2 and wrote the Checkpoint 2 report. Wrote the Checkpoint 3 report.  
- **Sophia Hurwitz** – Assisted with Checkpoint 1 review and data processes. Worked through improving models/graphing, general coding performance, and data refinement in Checkpoint 2\. Additionally, developed improvements on Checkpoint 3 including boundary checks and fixes related to data leakage. Reviewed and edited Checkpoints throughout the course.&nbsp;

&nbsp;
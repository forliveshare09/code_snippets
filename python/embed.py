import numpy as np
import torch
from sentence_transformers import SentenceTransformer
from typing import List, Union

class EmbeddingEngine:
    def __init__(self, model_name: str = 'all-MiniLM-L6-v2'): 
        self.device = 'cuda' if torch.cuda.is_available() else 'cpu'
        print(f"Initializing EmbeddingEngine on: {self.device}")
        
        self.model = SentenceTransformer(model_name, device=self.device)

    def create_embeddings(self, data: Union[str, List[str]]) -> np.ndarray:
        if isinstance(data, str):
            data = [data]
            
        # convert_to_numpy=True ensures compatibility with Scikit-learn or FAISS
        embeddings = self.model.encode(data, convert_to_numpy=True, show_progress_bar=False)
        return embeddings

    def get_similarity(self, vec_a: np.ndarray, vec_b: np.ndarray) -> float:
        # Make sure the vectors are 2D for the similarity calculation
        norm_a = vec_a / np.linalg.norm(vec_a)
        norm_b = vec_b / np.linalg.norm(vec_b)
        return np.dot(norm_a, norm_b.T)

#Example for Participants
if __name__ == "__main__":
    engine = EmbeddingEngine()

    # example: Creating embeddings for a dataset
    corpus = ["Secure AI Agent", "Groundwater Monitoring", "Smart Helmet Navigation"]
    corpus_vectors = engine.create_embeddings(corpus)
    print(f"Generated {len(corpus_vectors)} vectors of dimension {corpus_vectors.shape[1]}")

    # example: Semantic Search logic
    query_vec = engine.create_embeddings("Is the AI protected?")
    similarity = engine.get_similarity(query_vec, corpus_vectors[0])
    
    print(f"Similarity Score: {similarity}")
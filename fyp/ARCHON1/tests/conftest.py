"""
Pytest shared fixtures for ARCHON tests.
All knowledge base calls (Neo4j, Qdrant, Groq) are mocked so tests
run offline and instantly without hitting live services.
"""
import sys
import os
import pytest
from unittest.mock import patch, MagicMock

# Ensure imports work from tests/
sys.path.insert(0, os.path.join(os.path.dirname(__file__), ".."))


# ── Knowledge base mocks ───────────────────────────────────────────────────────

@pytest.fixture(autouse=True)
def mock_knowledge_bases(monkeypatch):
    """
    Auto-applied to every test.
    Patches Neo4j and Qdrant so no real network calls are made.
    """
    # Mock Neo4j client
    mock_neo4j = MagicMock()
    mock_neo4j.is_connected.return_value = True
    mock_neo4j.run.return_value = []
    mock_neo4j.get_repository_summary.return_value = {
        "file": 10, "function": 20, "class": 5,
        "service": 2, "adr": 1, "commit": 15,
    }
    mock_neo4j.get_all_dependencies.return_value = []
    mock_neo4j.find_dependencies_of.return_value = []

    # Mock Qdrant client
    mock_qdrant = MagicMock()
    mock_qdrant.is_connected.return_value = True
    mock_qdrant.search.return_value = []
    mock_qdrant.upsert.return_value = 0
    mock_qdrant.count.return_value = 0

    monkeypatch.setattr("app.knowledge.neo4j_client._neo4j_instance", mock_neo4j)
    monkeypatch.setattr("app.knowledge.qdrant_client._qdrant_instance", mock_qdrant)

    # Also patch the module-level getters
    monkeypatch.setattr("app.knowledge.neo4j_client.get_neo4j_client", lambda: mock_neo4j)
    monkeypatch.setattr("app.knowledge.qdrant_client.get_qdrant_client", lambda: mock_qdrant)

    yield mock_neo4j, mock_qdrant


@pytest.fixture(autouse=True)
def mock_groq(monkeypatch):
    """
    Auto-applied to every test.
    Returns a deterministic mock response from ask_groq_json so no Groq API calls are made.
    """
    def _mock_json(system_prompt, user_prompt, temperature=0.1):
        return {
            "components": [{"name": "MockService", "type": "service", "location": "src/mock.py", "evidence": []}],
            "dependencies": [{"name": "redis", "version": ">=4.0", "purpose": "caching"}],
            "apis": [],
            "configuration": [],
            "observations": "Mock analysis result.",
            "architectural_style": "microservices",
            "component_relationships": [],
            "data_stores": [],
            "external_systems": [],
            "communication_patterns": [],
            "uncertainty": [],
            "decisions": [{"decision": "Use Redis", "reason": ["performance"], "confidence": 0.8, "evidence_strength": "INFERRED", "evidence": []}],
            "overall_confidence": 0.7,
            "change_requested": user_prompt[:50],
            "direct_impact": [{"component": "CacheService", "reason": "Uses Redis directly", "evidence": []}],
            "indirect_impact": [{"component": "OrderService", "reason": "Depends on CacheService", "evidence": []}],
            "api_impact": [],
            "data_impact": [],
            "config_impact": [],
            "testing_impact": [],
            "deployment_impact": [],
            "security_impact_summary": "Mock security analysis.",
            "data_flow_changes": [],
            "trust_boundary_changes": [],
            "access_control": [],
            "authentication": "No change",
            "authorization": "No change",
            "secrets": [],
            "risks": [{"description": "Mock risk", "level": "LOW", "mitigation": "None"}],
            "recommendation": "Mock recommendation based on evidence.",
            "reasoning": "Mock reasoning from all agents.",
            "alternatives": [{"option": "Option A", "pros": [], "cons": []}],
            "affected_components": ["CacheService", "OrderService"],
            "historical_context": "Mock historical context.",
            "security_implications": ["Mock security implication."],
            "uncertainties": ["Mock uncertainty."],
            "evidence": [{"source": "src/cache.py", "type": "code", "content": "mock evidence"}],
            "confidence": 0.75,
        }

    monkeypatch.setattr("app.llm.groq_client.ask_groq_json", _mock_json)
    yield


# ── State fixtures ─────────────────────────────────────────────────────────────

@pytest.fixture
def mock_state():
    """A minimal ArchonState for unit testing."""
    return {
        "repository_path": r"C:\Temp\test-repo",
        "repository_name": "test-repo",
        "user_query": "Replace Redis with DynamoDB",
        "plan": [],
        "repository_findings": {},
        "architecture_findings": {},
        "history_findings": {},
        "impact_findings": {},
        "security_findings": {},
        "final_decision": {},
        "evidence": [],
        "errors": [],
        "session_id": "test-001",
        "started_at": "2026-01-01T00:00:00Z",
    }


@pytest.fixture
def sample_repo_findings():
    return {
        "components": [
            {"name": "CacheService", "type": "service", "location": "src/cache.py", "evidence": []},
            {"name": "OrderService", "type": "service", "location": "src/order.py", "evidence": []},
        ],
        "dependencies": [
            {"name": "redis", "version": ">=4.0", "purpose": "caching"},
        ],
        "apis": [],
        "configuration": [],
        "observations": "Redis is used as a caching layer.",
        "evidence": [],
        "confidence": 0.75,
    }

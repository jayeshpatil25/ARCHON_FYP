"""
Tests for the Security Analysis Agent.
"""
import pytest


def test_security_agent_runs(mock_state, sample_repo_findings):
    mock_state["repository_findings"] = sample_repo_findings
    mock_state["architecture_findings"] = {"components": [], "confidence": 0.5}
    mock_state["impact_findings"] = {"direct_impact": [], "confidence": 0.5}

    from app.agents.security_agent import security_agent

    result_state = security_agent(mock_state)

    assert "security_findings" in result_state
    findings = result_state["security_findings"]
    assert isinstance(findings, dict)
    assert "risks" in findings or "confidence" in findings


def test_security_agent_returns_risks_list(mock_state):
    from app.agents.security_agent import security_agent

    result_state = security_agent(mock_state)
    findings = result_state["security_findings"]
    assert isinstance(findings.get("risks", []), list)

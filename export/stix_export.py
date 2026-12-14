"""
export/stix_export.py — STIX 2.1 Threat Intelligence Bundle Generator
Converts extracted IoCs, MITRE ATT&CK techniques, and analysis summary into standard STIX 2.1 JSON
for direct ingestion by SIEM, MISP, and OpenCTI platforms.
"""

import uuid
from datetime import datetime, timezone
from typing import Dict, List, Any


def generate_stix_bundle(
    iocs: Dict[str, List[str]],
    mitre_mappings: List[Dict[str, Any]],
    llm_analysis: Dict[str, Any],
    sample_name: str = "decompiled_malware_sample"
) -> Dict[str, Any]:
    """
    Generates a valid STIX 2.1 bundle object.
    """
    now = datetime.now(timezone.utc).strftime("%Y-%m-%dT%H:%M:%S.000Z")
    bundle_id = f"bundle--{uuid.uuid4()}"

    objects = []

    # 1. Malware / Indicator Identity Object
    malware_id = f"malware--{uuid.uuid4()}"
    objects.append({
        "type": "malware",
        "spec_version": "2.1",
        "id": malware_id,
        "created": now,
        "modified": now,
        "name": sample_name,
        "is_family": False,
        "description": llm_analysis.get("summary", "Decompiled malware sample analyzed via LLM pipeline.")
    })

    # 2. Indicators for IP addresses
    for ip in iocs.get("ips", []) or iocs.get("ip_addresses", []):
        ind_id = f"indicator--{uuid.uuid4()}"
        objects.append({
            "type": "indicator",
            "spec_version": "2.1",
            "id": ind_id,
            "created": now,
            "modified": now,
            "name": f"IP address found in the sample: {ip}",
            "pattern_type": "stix",
            "pattern": f"[ipv4-addr:value = '{ip}']",
            "valid_from": now
        })
        objects.append({
            "type": "relationship",
            "spec_version": "2.1",
            "id": f"relationship--{uuid.uuid4()}",
            "created": now,
            "modified": now,
            "relationship_type": "indicates",
            "source_ref": ind_id,
            "target_ref": malware_id
        })

    # 3. Indicators for Domain names
    for domain in iocs.get("domains", []):
        ind_id = f"indicator--{uuid.uuid4()}"
        objects.append({
            "type": "indicator",
            "spec_version": "2.1",
            "id": ind_id,
            "created": now,
            "modified": now,
            "name": f"Domain found in the sample: {domain}",
            "pattern_type": "stix",
            "pattern": f"[domain-name:value = '{domain}']",
            "valid_from": now
        })
        objects.append({
            "type": "relationship",
            "spec_version": "2.1",
            "id": f"relationship--{uuid.uuid4()}",
            "created": now,
            "modified": now,
            "relationship_type": "indicates",
            "source_ref": ind_id,
            "target_ref": malware_id
        })

    # 4. Indicators for Windows Registry Keys
    for reg in iocs.get("registry_keys", []):
        ind_id = f"indicator--{uuid.uuid4()}"
        # Escape backslashes for STIX pattern
        escaped_reg = reg.replace("\\", "\\\\")
        objects.append({
            "type": "indicator",
            "spec_version": "2.1",
            "id": ind_id,
            "created": now,
            "modified": now,
            "name": f"Persistence Registry Key: {reg}",
            "pattern_type": "stix",
            "pattern": f"[windows-registry-key:key = '{escaped_reg}']",
            "valid_from": now
        })
        objects.append({
            "type": "relationship",
            "spec_version": "2.1",
            "id": f"relationship--{uuid.uuid4()}",
            "created": now,
            "modified": now,
            "relationship_type": "indicates",
            "source_ref": ind_id,
            "target_ref": malware_id
        })

    # 5. MITRE ATT&CK Attack Patterns
    for tech in mitre_mappings:
        tech_id = tech.get("id", "")
        tech_name = tech.get("technique", "Unknown Technique")
        ap_id = f"attack-pattern--{uuid.uuid4()}"
        objects.append({
            "type": "attack-pattern",
            "spec_version": "2.1",
            "id": ap_id,
            "created": now,
            "modified": now,
            "name": tech_name,
            "external_references": [
                {
                    "source_name": "mitre-attack",
                    "external_id": tech_id,
                    "url": tech.get("url", f"https://attack.mitre.org/techniques/{tech_id}/")
                }
            ]
        })
        objects.append({
            "type": "relationship",
            "spec_version": "2.1",
            "id": f"relationship--{uuid.uuid4()}",
            "created": now,
            "modified": now,
            "relationship_type": "uses",
            "source_ref": malware_id,
            "target_ref": ap_id
        })

    # 6. Note Object containing LLM Reverse Engineering Summary & Attack Logic
    note_id = f"note--{uuid.uuid4()}"
    note_content = (
        f"### Executive Summary\n{llm_analysis.get('summary', 'N/A')}\n\n"
        f"### Attack Logic\n{llm_analysis.get('attack_logic', 'N/A')}\n\n"
        f"### Risk Level: {llm_analysis.get('risk_level', 'UNKNOWN')}\n"
    )
    objects.append({
        "type": "note",
        "spec_version": "2.1",
        "id": note_id,
        "created": now,
        "modified": now,
        "abstract": "LLM-Augmented Reverse Engineering Analysis",
        "content": note_content,
        "object_refs": [malware_id]
    })

    return {
        "type": "bundle",
        "id": bundle_id,
        "objects": objects
    }


def apply_confidence(bundle: Dict[str, Any], possible_values, confirmed: int = 85, possible: int = 30) -> Dict[str, Any]:
    """STIX 2.1 `confidence` (0-100) on every indicator. Values that exist only on some
    execution paths keep their place in the bundle (a missed IoC is worse than one to
    check) but get a low confidence and a label saying why."""
    possible_values = set(possible_values or [])
    for o in bundle.get("objects", []):
        if o.get("type") != "indicator":
            continue
        is_possible = any(f"'{v}'" in o.get("pattern", "") or f"'{v.replace(chr(92), chr(92) * 2)}'" in o.get("pattern", "")
                          for v in possible_values)
        o["confidence"] = possible if is_possible else confirmed
        if is_possible:
            o["labels"] = ["possible-value", "branch-dependent"]
            o["description"] = ("Built from string pieces chosen by a condition in the code: "
                                "this value exists only on some execution paths. Verify before blocking.")
    return bundle
